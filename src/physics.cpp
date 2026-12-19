#include "physics.h"
#include <algorithm>
#include <cmath>
#include <iostream>

void PhysicsBody::updateVelocity(float dt) {
    velocity.x += acceleration.x * dt;
    velocity.y += acceleration.y * dt;
    velocity.z += acceleration.z * dt;
}

void PhysicsBody::updatePosition(float dt) {
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;
    position.z += velocity.z * dt;
}

void PhysicsBody::updateMomentum() {
    momentum.x = mass * velocity.x;
    momentum.y = mass * velocity.y;
    momentum.z = mass * velocity.z;
}

void PhysicsBody::getPosition() const {
    std::cout << "Position:\nX: " << position.x << " Y: " << position.y
              << " Z: " << position.z << std::endl;
}

void gravity(PhysicsBody& body, float gravityForce, float groundLevel) {
    bool isAboveGround = (body.position.y - body.radius) > groundLevel;
    if (isAboveGround || body.velocity.y > 0.0f) {
        body.acceleration.y = -gravityForce;
    } else {
        body.acceleration.y = 0.0f;
    }
}

void World::addBody(int id, float x, float y, float z, float bodyRestitution,
                    float radius, float mass) {
    if (id < 0) {
        return;
    }

    if (static_cast<std::size_t>(id) >= bodies.size()) {
        bodies.resize(static_cast<std::size_t>(id) + 1);
    }

    PhysicsBody body;
    body.position = {x, y, z};
    body.restitution = bodyRestitution;
    body.radius = radius;
    body.mass = mass;
    bodies[static_cast<std::size_t>(id)] = body;
}

void World::running(int runs, float gravitationalForce, float dt) {
    for (int run = 0; run < runs; ++run) {
        for (PhysicsBody& body : bodies) {
            gravity(body, gravitationalForce, groundLevel);
            body.updateVelocity(dt);
            body.updateMomentum();
            body.updatePosition(dt);
            if (body.position.y - body.radius <= groundLevel) {
                body.position.y = groundLevel + body.radius;
                if (body.velocity.y < 0.0f) {
                    body.velocity.y = -body.velocity.y * body.restitution;
                }
            }
        }
        collision();
    }
}

void World::collision() {
    PhysicsVector3 difference;
    PhysicsVector3 normal;
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        for (std::size_t j = i + 1; j < bodies.size(); ++j) {
            difference.x = bodies[j].position.x - bodies[i].position.x;
            difference.y = bodies[j].position.y - bodies[i].position.y;
            difference.z = bodies[j].position.z - bodies[i].position.z;

            const float radiiSum = bodies[i].radius + bodies[j].radius;
            const float distSq = difference.x * difference.x +
                                 difference.y * difference.y +
                                 difference.z * difference.z;

            if (distSq <= radiiSum * radiiSum) {
                std::cout << "Collision between bodies " << i << " and " << j << std::endl;

                float distance = std::sqrt(distSq);
                if (distance <= 0.0001f) {
                    normal = {0.0f, 1.0f, 0.0f};
                    distance = 0.0f;
                } else {
                    normal.x = difference.x / distance;
                    normal.y = difference.y / distance;
                    normal.z = difference.z / distance;
                }

                float overlap = radiiSum - distance;
                bodies[i].position.x -= normal.x * overlap * 0.5f;
                bodies[i].position.y -= normal.y * overlap * 0.5f;
                bodies[i].position.z -= normal.z * overlap * 0.5f;
                bodies[j].position.x += normal.x * overlap * 0.5f;
                bodies[j].position.y += normal.y * overlap * 0.5f;
                bodies[j].position.z += normal.z * overlap * 0.5f;

                PhysicsVector3 relativeVelocity;
                relativeVelocity.x = bodies[j].velocity.x - bodies[i].velocity.x;
                relativeVelocity.y = bodies[j].velocity.y - bodies[i].velocity.y;
                relativeVelocity.z = bodies[j].velocity.z - bodies[i].velocity.z;

                float velocityAlongNormal =
                    relativeVelocity.x * normal.x +
                    relativeVelocity.y * normal.y +
                    relativeVelocity.z * normal.z;

                if (velocityAlongNormal > 0.0f) {
                    continue;
                }

                float restitution =
                    std::min(bodies[i].restitution, bodies[j].restitution);

                float inverseMassI =
                    (bodies[i].mass > 0.0f) ? (1.0f / bodies[i].mass) : 0.0f;
                float inverseMassJ =
                    (bodies[j].mass > 0.0f) ? (1.0f / bodies[j].mass) : 0.0f;
                if (inverseMassI + inverseMassJ == 0.0f) {
                    continue;
                }

                float impulseScalar = -(1.0f + restitution) * velocityAlongNormal;
                impulseScalar /= (inverseMassI + inverseMassJ);

                PhysicsVector3 impulse = {
                    normal.x * impulseScalar,
                    normal.y * impulseScalar,
                    normal.z * impulseScalar
                };

                bodies[i].velocity.x -= impulse.x * inverseMassI;
                bodies[i].velocity.y -= impulse.y * inverseMassI;
                bodies[i].velocity.z -= impulse.z * inverseMassI;

                bodies[j].velocity.x += impulse.x * inverseMassJ;
                bodies[j].velocity.y += impulse.y * inverseMassJ;
                bodies[j].velocity.z += impulse.z * inverseMassJ;

                bodies[i].updateMomentum();
                bodies[j].updateMomentum();
            }
        }
    }
}
