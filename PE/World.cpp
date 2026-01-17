#include "World.h"
#include "Body.h"
#include "Collisions.h"

const float World::MinBodySize = 0.01f * 0.01f;
const float World::MaxBodySize = 1000.f * 1000.f;

const float World::MinDensity = 0.5f;	 // g/cm³
const float World::MaxDensity = 21.4f;	 // g/cm³

World::World()
{
	gravity = Vector2f(0.f, 700.f);
	this->circleBodies = vector<Body*>();
	this->boxBodies = vector<Body*>();
}

void World::step(float dt)
{
	this->sortBoxes();
	this->sortCircles();
	this->integrateBodies(dt);
	this->detectCollisions();

	// screen collisions
	for (auto* body : this->boxBodies)
		collideWithWalls(1200, 800, body);

	for (auto* body : this->circleBodies)
		collideWithWalls(1200, 800, body);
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
	this->boxBodies[1]->addForce(force);
}

void World::collideWithWalls(float x, float y, Body*& body)
{
	if (body->getPosition().x < 0)
		body->MoveTo(Vector2f(body->getPosition().x + x, body->getPosition().y));
	else if (body->getPosition().x > x)
		body->MoveTo(Vector2f(body->getPosition().x - x, body->getPosition().y));
	if (body->getPosition().y < 0)
		body->MoveTo(Vector2f(body->getPosition().x, body->getPosition().y + y));
	else if (body->getPosition().y > y)
		body->MoveTo(Vector2f(body->getPosition().x, body->getPosition().y - y));
}


void World::integrateBodies(float dt)
{
	for (Body* b : circleBodies)
		b->Integrate(dt, this->gravity);
	
	for (Body* b : boxBodies)
		b->Integrate(dt, this->gravity);
}

void World::detectCollisions()
{
	for (auto& body : circleBodies)
		body->setColor(sf::Color::Green);

	for (auto& body : boxBodies)
		body->setColor(sf::Color::Blue);

	for (size_t i = 0; i < circleBodies.size(); i++) {
		Body* bodyA = circleBodies[i];
		for (size_t j = i + 1; j < circleBodies.size(); j++) {
			Body* bodyB = circleBodies[j];
			Vector2f normal;
			float depth;
			if (Collisions::CircleVsCircle(*bodyA, *bodyB, normal, depth)) {
				resolveCollisions(bodyA, bodyB, normal, depth);

				realisticCollisionResponse(bodyA, bodyB, normal, depth);
			}
		}
		for (size_t j = 0; j < boxBodies.size(); j++)
		{
			Body* bodyB = boxBodies[j];
			Vector2f normal;
			float depth;
			if (Collisions::CircleVsPolygon(
				bodyA->getPosition(), static_cast<Circle*>(bodyA->shape)->radius, 
				bodyB->getPosition(), bodyB->GetTransformedVertices(), bodyB->shape->getVerticesCount(), 
				normal, depth)) 
			{
				resolveCollisions(bodyA, bodyB, normal, depth);

				realisticCollisionResponse(bodyA, bodyB, normal, depth);
			}
		}
	}
	for (size_t i = 0; i < boxBodies.size(); i++)
	{
		Body* bodyA = boxBodies[i];
		for (size_t j = i + 1; j < boxBodies.size(); j++) {
			Body* bodyB = boxBodies[j];
			Vector2f normal;
			float depth;
			//harcode values 4s for boxes
			if (Collisions::PolygonVsPolygon(
				bodyA->getPosition(), bodyA->GetTransformedVertices(), 4, 
				bodyB->getPosition(), bodyB->GetTransformedVertices(), 4, 
				normal, depth)) 
			{
				resolveCollisions(bodyA, bodyB, normal, depth);

				realisticCollisionResponse(bodyA, bodyB, normal, depth);
			}
		}
	}
}

void World::resolveCollisions(Body* bodyA, Body* bodyB, Vector2f normal, float depth)
{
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

void World::realisticCollisionResponse(Body* bodyA, Body* bodyB, Vector2f normal, float depth)
{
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

void World::sortBoxes()
{
	std::sort(boxBodies.begin(), boxBodies.end(),
		[](const Body* a, const Body* b)
		{
			return a->getPosition().y > b->getPosition().y; // najdonji prvi
		});
}

void World::sortCircles()
{
	std::sort(circleBodies.begin(), circleBodies.end(),
		[](const Body* a, const Body* b)
		{
			return a->getPosition().y > b->getPosition().y; // najdonji prvi
		});
}


void World::AddBody(Body* body)
{
	switch (body->shape->type)
	{
	case ShapeType::Circle:
		this->circleBodies.push_back(body);
		break;

	case ShapeType::Box:
		this->boxBodies.push_back(body);
		break;

	default:
		break;
	}
}

void World::RemoveBody(Body* body)
{
	switch (body->shape->type)
	{
	case ShapeType::Circle:
		this->circleBodies.erase(std::remove(this->circleBodies.begin(), this->circleBodies.end(), body), this->circleBodies.end());
		break;
	case ShapeType::Box:
		this->boxBodies.erase(std::remove(this->boxBodies.begin(), this->boxBodies.end(), body), this->boxBodies.end());
		break;
	default:
		break;
	}
}

bool World::getBody(int index, Body* body, ShapeType type)
{
	body = nullptr;
	switch (type)
	{
	case ShapeType::Circle:
		if (index >= 0 && index < circleBodies.size())
		{
			body = circleBodies[index];
			return true;
		}
		break;
	case ShapeType::Box:
		if (index >= 0 && index < boxBodies.size())
		{
			body = boxBodies[index];
			return true;
		}
		break;
	default:
		break;
	}

	return false;
}

int World::getBodyCount()
{
	return this->boxBodies.size() + this->circleBodies.size();
}

std::vector<Body*> World::getBodies()
{	
	std::vector<Body*> result;
	result.reserve(circleBodies.size() + boxBodies.size());

	result.insert(result.end(), circleBodies.begin(), circleBodies.end());
	result.insert(result.end(), boxBodies.begin(), boxBodies.end());
	
	return result;
}
