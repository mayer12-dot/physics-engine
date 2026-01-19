#include "World.h"
#include "Body.h"
#include "Collisions.h"
#include "Simulation.h"

const float World::MinBodySize = 0.01f * 0.01f;
const float World::MaxBodySize = 1000.f * 1000.f;

const float World::MinDensity = 0.5f;	 // g/cm³
const float World::MaxDensity = 21.4f;	 // g/cm³

World::World()
{
	gravity = Vector2f(0.f, 700.f);
	this->allBodies = vector<Body*>();
	this->contacts = vector<CollisionManifold*>();
}

void World::step(float dt, int iterations)
{
	iterations = math::Clamp(iterations, MinIterations, MaxIterations);

	float subDt = dt / static_cast<float>(iterations);
	for (size_t i = 0; i < iterations; i++)
	{
		this->integrateBodies(subDt);
		this->sortAllBodies();
		this->detectCollisions();
	}
	
}

void World::moveBody(Vector2f dir)
{
	const float forceMagnitude = 400.f;
	dir = math::Normalize(dir);
	//cout << "Move direction: " << dir.x << ", " << dir.y << endl;
	if (math::Length(dir) < 1e-6f)
		return;

	Vector2f force = dir * forceMagnitude;
	//cout << "Position before force: " << this->boxBodies[1]->getPosition().x << ", " << this->boxBodies[1]->getPosition().y << endl;
	this->allBodies[1]->addForce(force);
}

bool World::Collide(Body* bodyA, Body* bodyB, Vector2f& normal, float& depth)
{
	if (bodyA->shape->type == ShapeType::Circle && bodyB->shape->type == ShapeType::Circle) {
		return Collisions::CircleVsCircle(*bodyA, *bodyB, normal, depth);
	}
	else if (bodyA->shape->type == ShapeType::Box && bodyB->shape->type == ShapeType::Box) {
		return Collisions::PolygonVsPolygon(
			bodyA->getPosition(), bodyA->GetTransformedVertices(), 4,
			bodyB->getPosition(), bodyB->GetTransformedVertices(), 4,
			normal, depth);
	}
	else if (bodyA->shape->type == ShapeType::Circle && bodyB->shape->type == ShapeType::Box) {
		return Collisions::CircleVsPolygon(
			bodyA->getPosition(), static_cast<Circle*>(bodyA->shape)->radius,
			bodyB->getPosition(), bodyB->GetTransformedVertices(), bodyB->shape->getVerticesCount(),
			normal, depth);
	}
	else if (bodyA->shape->type == ShapeType::Box && bodyB->shape->type == ShapeType::Circle) {
		if (Collisions::CircleVsPolygon(
			bodyB->getPosition(), static_cast<Circle*>(bodyB->shape)->radius,
			bodyA->getPosition(), bodyA->GetTransformedVertices(), bodyA->shape->getVerticesCount(),
			normal, depth))
		{

			normal = -normal; // Invert normal for correct response
			return true;
		}
	}
}

void World::integrateBodies(float dt)
{
	int x = Simulation::getWindowWidth();
	int y = Simulation::getWindowHight();
	for (auto& body : allBodies)
	{
		AABB aabb = body->getAABB();
		if (aabb.Min.y > y || aabb.Max.x < 0 || aabb.Min.x > x)
			this->RemoveBody(body);
		body->Integrate(dt, gravity);
	}

}

void World::detectCollisions()
{
	for (auto& body : allBodies)
	if (body->shape->type == ShapeType::Box)
		body->setColor(sf::Color::Blue);
	else if (body->shape->type == ShapeType::Circle)
		body->setColor(sf::Color::Green);
	for (size_t i = 0; i < allBodies.size(); i++)
	{
		Body* bodyA = allBodies[i];
		for (size_t j = i + 1; j < allBodies.size(); j++) {
			Body* bodyB = allBodies[j];
			Vector2f normal = Vector2f::Zero;
			float depth = 0.f;
			
			if (this->Collide(bodyA, bodyB, normal, depth)) {
				CollisionManifold* collision = new CollisionManifold(bodyA, bodyB, normal, depth, Vector2f::Zero, Vector2f::Zero, 0);

				this->resolveCollisions(collision);

				this->contacts.push_back(collision);

				//realisticCollisionResponse(collision);
			}
		}
	}

	for (auto& contact : contacts)
	{
		this->realisticCollisionResponse(contact);
	}
	contacts.erase(contacts.begin(), contacts.end());
}

void World::resolveCollisions(CollisionManifold* collision)
{
	Body* bodyA = collision->A;
	Body* bodyB = collision->B;
	Vector2f normal = collision->normal;
	float depth = collision->penetrationDepth;
	Vector2f correction = normal * depth;
	if (!bodyA->IsStatic && !bodyA->moved && !bodyB->IsStatic && !bodyB->moved) {
		bodyA->position -= correction * (bodyB->Mass / (bodyA->Mass + bodyB->Mass));
		bodyB->position += correction * (bodyA->Mass / (bodyA->Mass + bodyB->Mass));
	}
	else if (!bodyA->IsStatic && !bodyA->moved) {
		bodyA->Move(-normal * depth);
	}
	else if (!bodyB->IsStatic && !bodyB->moved) {
		bodyB->Move(normal * depth);
	}
	//const float percent = 0.8f;   // 80% korekcije
	//const float slop = 0.01f;     // tolerancija

	//float correctedDepth = std::max(depth - slop, 0.0f);
	//Vector2f correction = normal * correctedDepth;

	//float invMassA = bodyA->IsStatic || bodyA->moved ? 0.0f : 1.0f / bodyA->Mass;
	//float invMassB = bodyB->IsStatic || bodyA->moved ? 0.0f : 1.0f / bodyB->Mass;
	//float sumInvMass = invMassA + invMassB;

	//if (sumInvMass == 0.0f)
	//	return; // static-static -> ignore

	//bodyA->position -= correction * (invMassA / sumInvMass);
	//bodyB->position += correction * (invMassB / sumInvMass);
	// Change color to indicate collision
	bodyA->setColor(sf::Color::Red);
	bodyB->setColor(sf::Color::Red);
}

void World::realisticCollisionResponse(CollisionManifold* collision)
{
	Body* bodyA = collision->A;
	Body* bodyB = collision->B;
	Vector2f normal = collision->normal;
	float depth = collision->penetrationDepth;

	Vector2f relativeVelocity = bodyB->linearVelocity - bodyA->linearVelocity;

	if (math::Dot(relativeVelocity, normal) > -0.01f)
		return; // Bodies are moving apart

	float e = std::min(bodyA->Restitution, bodyB->Restitution);

	float j = -(1.f + e) * math::Dot(relativeVelocity, normal);
	j /= bodyA->inverseMass + bodyB->inverseMass;

	Vector2f impulse = normal * j;

	bodyA->linearVelocity -= impulse * bodyA->inverseMass;
	bodyB->linearVelocity += impulse * bodyB->inverseMass;
}

void World::sortAllBodies()
{
	std::sort(allBodies.begin(), allBodies.end(),
		[](const Body* a, const Body* b)
		{
			return a->getPosition().y > b->getPosition().y; // najdonji prvi
		});
}


void World::AddBody(Body* body)
{
	this->allBodies.push_back(body);
}

void World::RemoveBody(Body* body)
{
	this->allBodies.erase(std::remove(this->allBodies.begin(), this->allBodies.end(), body), this->allBodies.end());
	cout << "Body removed. Total bodies: " << this->allBodies.size() << endl;
}

bool World::getBody(int index, Body* body, ShapeType type)
{
	body = nullptr;
	if (index >= 0 && index < allBodies.size())
	{
		body = allBodies[index];
		return true;
	}

	return false;
}

int World::getBodyCount()
{
	return this->allBodies.size();
}

std::vector<Body*> World::getBodies()
{	
	return this->allBodies;
}
