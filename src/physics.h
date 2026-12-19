#pragma once
#include <vector>
struct PhysicsVector3{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};
struct PhysicsBody
{
    PhysicsVector3 velocity;
    PhysicsVector3 position;
    PhysicsVector3 acceleration;
    PhysicsVector3 momentum;
    float radius=10;
    float restitution=0.1f;
    float mass=10;
    void updateVelocity(float dt);
    void updatePosition(float dt);
    void updateMomentum();
    void getPosition() const;
};
void gravity(PhysicsBody& body, float gravitationForce, float groundLevel);
struct World{
    float groundLevel = 0.0f;
    std::vector<PhysicsBody> bodies;
    void addBody(int id, float x, float y, float z, float bodyRestitution, float radius, float mass);
    void running(int runs, float gravitationForce, float dt);
    void collision();
};
