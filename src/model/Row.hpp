#pragma once
#include "Obstacle.hpp"
#include "Constants.hpp"

enum class RowType
{
    Grass,
    Road,
    River,
    Count
};

class Row
{
    RowType type = RowType::Grass;
    float speed = 0;
    unique_ptr<mt19937> randomGen;

    vector<Obstacle> obstacles;

    void AddObstacle()
    {
        float randomSize = 0;
        switch (type)
        {
        case RowType::Grass:
            randomSize = 1;
            break;
        case RowType::Road:
            randomSize = static_cast<float>((*randomGen)()) / mt19937::max();
            if (randomSize < 0.6f)
                randomSize = 1;
            else if (randomSize < 0.8f)
                randomSize = 2;
            else
                randomSize = 3;
            break;
        case RowType::River:
            randomSize = static_cast<float>((*randomGen)()) / mt19937::max() * (LOG_SIZE_MAX - LOG_SIZE_MIN) + LOG_SIZE_MIN;
            break;
        default:
            break;
        }
        obstacles.emplace_back();
        if (speed > 0)
            obstacles.back().positionX = -randomSize;
        else if (speed < 0)
            obstacles.back().positionX = MAP_WIDTH;
        obstacles.back().sizeX = randomSize;
    }

public:
    Row(const uint32_t seed)
    {
        randomGen = make_unique<mt19937>(seed);
    }
    RowType getType() const
    {
        return type;
    }
    float getSpeed() const
    {
        return speed;
    }
    int32_t getObstacleCount() const
    {
        return obstacles.size();
    }
    const Obstacle& getObstacle(const int32_t index) const
    {
        return obstacles.at(index);
    }
    void RemoveLastObstacle()
    {
        obstacles.erase(obstacles.end() - 1);
    }

    void Setup(const RowType type, const float speed)
    {
        this->type = type;
        this->speed = speed;

        if (type == RowType::Grass)
        {
            obstacles.emplace_back(); // Left edge
            obstacles.back().positionX = 0;
            obstacles.back().sizeX = 1;

            obstacles.emplace_back(); // Right edge
            obstacles.back().positionX = MAP_WIDTH - 1;
            obstacles.back().sizeX = 1;

            obstacles.emplace_back(); // One random
            obstacles.back().positionX = (*randomGen)() % (MAP_WIDTH - 2) + 1;
            obstacles.back().sizeX = 1;
        }
        else
        {
            //Make some time pass for obstacles to spawn
            for (int32_t i = 0; i < 100; i++)
                Update(0.1f);
        }
    }

    void Update(const float deltaTime)
    {
        if (obstacles.empty() ||
            speed > 0 && obstacles.back().positionX > OBSTACLE_DISTANCE ||
            speed < 0 && obstacles.back().positionX + obstacles.back().sizeX < MAP_WIDTH - OBSTACLE_DISTANCE)
        {
            AddObstacle();
        }
        for (int32_t i = 0; i < obstacles.size(); i++)
        {
            obstacles.at(i).positionX += speed * deltaTime;
            if (speed > 0 && obstacles.at(i).positionX > MAP_WIDTH ||
                speed < 0 && obstacles.at(i).positionX + obstacles.at(i).sizeX < 0)
            {
                obstacles.erase(obstacles.begin() + i);
                i--;
            }
        }
    }
};

