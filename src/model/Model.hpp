#pragma once
#include "Row.hpp"
#include "Input.hpp"
#include <SFML/System/Vector2.hpp>
#include <SFML/System/Err.hpp>

using namespace sf;

class CrossyRoadModel
{
    bool playerAlive = true;
    Vector2f playerPosition;
    vector<Row> rows;
    int32_t lastRowIndex = 0;
    uint32_t playerScore = 0;
    unique_ptr<mt19937> randomGen;
    float timePassed = 0.f;
    uint32_t totalMoves = 0;
    uint32_t seed;

    void AddRow(const RowType type)
    {
        const float speed = type != RowType::Grass ? lastRowIndex / 20.f + 0.2f + ((*randomGen)() % 15 / 10.f) : 0.f;
        float speedDir = ((*randomGen)() % 2 ? 1.f : -1.f) * speed;
        if (type != RowType::Grass && rows.back().getType() != RowType::Grass && speedDir / rows.back().getSpeed() > 0.95f && speedDir / rows.back().getSpeed() < 1.05f)
            speedDir = -speedDir;
        rows.emplace_back(lastRowIndex + seed);
        rows.back().Setup(type, speedDir);
        lastRowIndex++;
    }
    void RemoveRow()
    {
        rows.erase(rows.begin());
    }
    struct RayHit {
        float distance;
        float movement;
    };
    RayHit castRay(const Vector2f pos, const Vector2f dir) const
    {
        
        float dist = 0;
        while (dist < 10)
        {
            dist += 0.1f;
            const Vector2f currentPos = pos + dir * dist;

            const float rowID = static_cast<int32_t>(rows.size()) - (-currentPos.y + lastRowIndex);
            if (rowID < 0 || rowID >= static_cast<int32_t>(rows.size()))
                break;
            if (currentPos.x < 0 || currentPos.x >= MAP_WIDTH)
                break;
            const Row& row = rows.at(std::floor(rowID));
            bool anyCollides = false;
            for (int32_t k = 0; k < row.getObstacleCount(); k++)
            {
                const Obstacle& obs = row.getObstacle(k);
                const bool collides = currentPos.x >= obs.positionX && currentPos.x < obs.positionX + obs.sizeX;
                switch (row.getType())
                {
                case RowType::Grass: 
                case RowType::Road:
                    if (collides){
                        if (row.getType() == RowType::Grass) return {dist, 0.f};

                        const float carX = obs.positionX + obs.sizeX / 2.f; // sredina auta
                        const float dx = carX - pos.x; // poz-desno, neg-lijevo
                        const float trend = dx * row.getSpeed(); // poz-dalje, neg-bliže
                        
                        float movement = 0.f;
                        if (trend < 0.f) movement = 1.f;
                        else if (trend > 0.f) movement = -1.f;
                        return {dist, movement};
                    }
                    break;
                case RowType::River:
                    if (collides)
                        anyCollides = true;
                    break;
                }
            }
            if (row.getType() == RowType::River && !anyCollides)
                return {dist, 0.f};
        }
        return {dist, 0.f};
    }
public:
    CrossyRoadModel(const uint32_t seed)
        : seed(seed)
    {
        Reset(seed);
    }
    bool isPlayerAlive() const
    {
        return playerAlive;
    }
    uint32_t getPlayerScore() const
    {
        return playerScore;
    }
    Vector2f getPlayerPosition() const
    {
        return playerPosition;
    }
    const Row& getRow(const int32_t index) const
    {
        return rows.at(index);
    }
    int32_t getRowCount() const
    {
        return rows.size();
    }
    int32_t getLastRowIndex() const
    {
        return lastRowIndex;
    }
    int32_t getPlayerRowIndex() const
    {
        return static_cast<int32_t>(rows.size()) - (playerPosition.y + lastRowIndex);
    }
    uint32_t getSeed() const
    {
        return seed;
    }
    void Reset(const uint32_t seed)
    {
        this->seed = seed;
        playerAlive = true;
        rows.clear();
        lastRowIndex = 0;
        timePassed = 0;
        playerScore = 0;
        totalMoves = 0;
        playerPosition.x = MAP_WIDTH / 2;
        playerPosition.y = 0;
        randomGen = make_unique<mt19937>(seed);
        AddRow(RowType::Grass);
        //Remove random grass tile to prevent it from spawning inside the player
        rows.back().RemoveLastObstacle();
        AddRow(RowType::Grass);
        for (int32_t i = 0; i < GEN_NEXT_ROWS - 1; i++)
        {
            const RowType type = static_cast<RowType>((*randomGen)() % static_cast<int32_t>(RowType::Count));
            AddRow(type);
        }

        //Make some time pass for obstacles to spawn
        for (int32_t i = 0; i < 100; i++)
            Update(0.1f, Input::None);
    }
    bool CheckCollision(const bool testWhole)
    {
        const int32_t rowID = static_cast<int32_t>(rows.size()) - (playerPosition.y + lastRowIndex);
        const Row& playerRow = rows.at(rowID);
        for (int32_t i = 0; i < playerRow.getObstacleCount(); i++)
        {
            const Obstacle& obstacle = playerRow.getObstacle(i);
            if (!testWhole && playerPosition.x + 0.9f > obstacle.positionX && playerPosition.x + 0.1f <= obstacle.positionX + obstacle.sizeX)
                return true;
            if (testWhole && playerPosition.x + 0.2f > obstacle.positionX && playerPosition.x + 0.8f <= obstacle.positionX + obstacle.sizeX)
                return true;
        }
        return false;
    }

    vector<RayHit> castRayHits(const int32_t rayCount) const
    {
        vector<RayHit> result;
        const float diff = 2 * 3.141592f / rayCount;
        for (int32_t i = 0; i < rayCount; i++)
        {
            const Vector2f dir = Vector2f(std::cos(i * diff), std::sin(i * diff));
            const Vector2f pos = Vector2f(getPlayerPosition().x, -getPlayerPosition().y) + Vector2f(0.5f, 0.5f);
            result.push_back(castRay(pos, dir));
        }
        return result;
    }
    vector<float> castRays (int rayCount) {
        vector<float> distances;
        for(RayHit hit : castRayHits(rayCount)) 
            distances.push_back(hit.distance);
        return distances;
    }
    vector<double> getNetworkInputs (int rayCount) const {
        vector<double> inputs;
        for (RayHit hit : castRayHits(rayCount)) {
            inputs.push_back(hit.distance);
            inputs.push_back(hit.movement);
        }
        return inputs;
    }
    void Update(const float deltaTime, const Input action)
    {
        timePassed += deltaTime;
        Vector2f playerMove;
        switch (action)
        {
        case Input::Left:
            if (playerPosition.x > 0)
                playerMove = Vector2f(-0.5f, 0);
            break;
        case Input::Right:
            if (playerPosition.x < MAP_WIDTH - 1)
                playerMove = Vector2f(0.5f, 0);
            break;
        case Input::Up:
            playerMove = Vector2f(0, -1);
            break;
        case Input::Down:
            if (playerPosition.y < 0 && playerPosition.y + lastRowIndex < rows.size())
                playerMove = Vector2f(0, 1);
            break;
        default:
            break;
        }
        if (action != Input::None)
            totalMoves++;
        playerPosition += playerMove;
        if (std::abs(playerPosition.y) > playerScore)
            playerScore = std::abs(playerPosition.y);

        switch (rows.at(getPlayerRowIndex()).getType())
        {
        case RowType::Grass:
            if (CheckCollision(false))
                playerPosition -= playerMove;
            break;
        case RowType::River:
            if (!CheckCollision(true))
                playerAlive = false;
            else
                playerPosition.x += rows.at(getPlayerRowIndex()).getSpeed() * deltaTime;
            break;
        case RowType::Road:
            if (CheckCollision(false))
                playerAlive = false;
        default:
            break;
        }
        if (playerPosition.x + 0.2f < 0 || playerPosition.x + 0.8f > MAP_WIDTH)
            playerAlive = false;

        const int32_t rowID = static_cast<int32_t>(rows.size()) - (playerPosition.y + lastRowIndex);
        if (rowID > KEEP_PREV_ROWS)
            RemoveRow();
        if (rowID >= static_cast<int32_t>(rows.size()) - GEN_NEXT_ROWS)
            AddRow(static_cast<RowType>((*randomGen)() % static_cast<int32_t>(RowType::Count)));

        for (Row& n : rows)
            n.Update(deltaTime);
    }

    float getTimePassed() const
    {
        return timePassed;
    }

    uint32_t getTotalMoves() const
    {
        return totalMoves;
    }
};

