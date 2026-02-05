#include "World.h"
#include "Body.h"
#include "Collisions.h"
#include "Simulation.h"

World::World() { gravity = Vector2f(0.f, 700.f); 
this->allBodies = vector<Body*>(); 
this->contacts = vector<CollisionManifold*>(); 
this->contactPoints = vector<Vector2f*>(); }

void World::step(float dt, int totalIterations) 
{ 
	totalIterations = math::Clamp(totalIterations, MinIterations, MaxIterations); 
	float subDt = dt / static_cast<float>(totalIterations); 
	for (size_t i = 0; i < totalIterations; i++) 
	{ this->deleteContacts(); 
	this->integrateBodies(subDt); 
	this->sortAllBodies(); this->detectCollisions(); 
	} 
} 
void World::moveBody(Vector2f dir) 
{ 
	const float forceMagnitude = 400.f; 
	dir = math::Normalize(dir); 
	if (math::Length(dir) < 1e-6f) 
		return; 
	Vector2f force = dir * forceMagnitude; 
	this->allBodies[1]->addForce(force); 
} 
void World::integrateBodies(float dt) 
{ 
	int x = Simulation::getWindowWidth(); 
	int y = Simulation::getWindowHight(); 
	for (auto& body : allBodies) 
	{ 
		AABB aabb = body->getAABB(); 
		if (aabb.Min.y > y || aabb.Max.x < 0 || aabb.Min.x > x) 
			this->RemoveBody(body); body->Integrate(dt, gravity); 
	} 
} 
void World::detectCollisions() 
{ 
	for (auto& body : allBodies) 
	{ 
		if (body->shape->type == ShapeType::Box) 
			body->setColor(sf::Color::Blue); 
		else if (body->shape->type == ShapeType::Circle) 
			body->setColor(sf::Color::Green); 
	} 
	this->BraodPhase(); 
	this->NarrowPhase(); 
} 
void World::separateBodies(CollisionManifold* collision) 
{ 
	this->contactPoints.push_back(&collision->contactPoint1); 
	if (collision->contactPointCount == 2) 
		this->contactPoints.push_back(&collision->contactPoint2); 
	Body* bodyA = collision->A; 
	Body* bodyB = collision->B; 
	Vector2f normal = collision->normal; 
	float depth = collision->penetrationDepth; 
	Vector2f correction = normal * depth; 
	if (!bodyA->IsStatic && !bodyA->moved && !bodyB->IsStatic && !bodyB->moved) 
	{ 
		bodyA->position -= correction * (bodyB->Mass / (bodyA->Mass + bodyB->Mass)); 
		bodyB->position += correction * (bodyA->Mass / (bodyA->Mass + bodyB->Mass)); 
	} 
	else if (!bodyA->IsStatic && !bodyA->moved) 
	{ 
		bodyA->Move(-normal * depth); 
	} 
	else if (!bodyB->IsStatic && !bodyB->moved) 
	{ 
		bodyB->Move(normal * depth); 
	} 
	// Change color to indicate collision 
	bodyA->setColor(sf::Color::Red); 
	bodyB->setColor(sf::Color::Red); 
} 
void World::basicCollisionResponse(CollisionManifold* collision) 
{ 
	Body* bodyA = collision->A; 
	Body* bodyB = collision->B; 
	Vector2f normal = collision->normal; 
	float depth = collision->penetrationDepth; 
	Vector2f relativeVelocity = bodyB->linearVelocity - bodyA->linearVelocity; 
	if (math::Dot(relativeVelocity, normal) > -0.01f) 
		return; 
	// Bodies are moving apart 
	float e = std::min(bodyA->Restitution, bodyB->Restitution);
	float j = -(1.f + e) * math::Dot(relativeVelocity, normal); 
	j /= bodyA->inverseMass + bodyB->inverseMass; 
	Vector2f impulse = normal * j; 
	bodyA->linearVelocity -= impulse * bodyA->inverseMass; 
	bodyB->linearVelocity += impulse * bodyB->inverseMass; 
} 
void World::angularCollisionResponse(CollisionManifold* collision) 
{ 
	Body* bodyA = collision->A; 
	Body* bodyB = collision->B; 
	Vector2f normal = collision->normal; 
	Vector2f contact1 = collision->contactPoint1; 
	Vector2f contact2 = collision->contactPoint2; 
	int contactCount = collision->contactPointCount; 
	float e = std::min(bodyA->Restitution, bodyB->Restitution); 
	Vector2f contactList[] = { contact1, contact2 }; 
	std::vector<Vector2f> impulses(contactCount, Vector2f{ 0,0 }); 
	std::vector<Vector2f> positionImpulses(contactCount, Vector2f{ 0,0 }); 
	//impulses.reserve(contactCount); 
	for (size_t i = 0; i < contactCount; i++) 
	{ 
		Vector2f ra = contactList[i] - bodyA->position; 
		Vector2f rb = contactList[i] - bodyB->position; 
		Vector2f raPerp{-ra.y, ra.x}; 
		Vector2f rbPerp{-rb.y, rb.x};
		Vector2f angularLinearVelosityA = raPerp * bodyA->getAngularVelosity(); 
		Vector2f angularLinearVelosityB = rbPerp * bodyB->getAngularVelosity(); 
		Vector2f relativeVelocity = (bodyB->linearVelocity + angularLinearVelosityB) - (bodyA->linearVelocity + angularLinearVelosityA); 
		float contactVelocityMag = math::Dot(relativeVelocity, normal); 
		bool isRestingContact = std::abs(contactVelocityMag) < RESTING_THRESHOLD && collision->penetrationDepth > 0.0f; 
		if (isRestingContact) { e = 0.0f; } float restitution = e; 
		if (std::abs(contactVelocityMag) < 1.0f) restitution = 0.0f; 
		float raPerpDotN = math::Dot(raPerp, normal); 
		float rbPerpDotN = math::Dot(rbPerp, normal); 
		float denom = bodyA->inverseMass + bodyB->inverseMass + (raPerpDotN * raPerpDotN) * bodyA->inverseInertia + (rbPerpDotN * rbPerpDotN) * bodyB->inverseInertia; 
		float j = -contactVelocityMag; 
		j *= (1.f + restitution); 
		j /= denom;
		j /= contactCount; 
		float bias = 0.0f; 
		if (collision->penetrationDepth > PENETRATION_SLOP) 
		{ 
			bias = BAUMGARTE * (collision->penetrationDepth - PENETRATION_SLOP); 
		} 
		float jp = -bias / denom; 
		jp /= contactCount; 
		Vector2f impulse = normal * j; 
		impulses[i] = impulse; 
		Vector2f impulsePosition = normal * jp; 
		positionImpulses[i] = impulsePosition; 
	} 
	for (size_t i = 0; i < contactCount; i++) 
	{ 
		Vector2f ra = contactList[i] - bodyA->position; 
		Vector2f rb = contactList[i] - bodyB->position; 
		Vector2f impulse = impulses[i]; 
		Vector2f positionImpulse = positionImpulses[i]; 
		bodyA->linearVelocity += -impulse * bodyA->inverseMass; 
		bodyA->setAngularVelocity(bodyA->getAngularVelosity() - math::Cross(ra, impulse) * bodyA->inverseInertia);
		bodyB->linearVelocity += impulse * bodyB->inverseMass; 
		bodyB->setAngularVelocity(bodyB->getAngularVelosity() + math::Cross(rb, impulse) * bodyB->inverseInertia); 
		bodyA->position -= positionImpulse * bodyA->inverseMass; 
		bodyB->position += positionImpulse * bodyB->inverseMass; 
	} 
} 
void World::angularCollisionResponseWithFriction(CollisionManifold* collision) 
{ 
	Body* bodyA = collision->A; 
	Body* bodyB = collision->B; 
	Vector2f normal = collision->normal; 
	Vector2f contact1 = collision->contactPoint1; 
	Vector2f contact2 = collision->contactPoint2; 
	int contactCount = collision->contactPointCount; 
	//prevent two circles from merging into eachother 
	collision->penetrationDepth = std::min(collision->penetrationDepth, MAX_PENETRATION); 
	float e = std::min(bodyA->Restitution, bodyB->Restitution); 
	float SF = std::sqrt(bodyA->StaticFriction * bodyB->StaticFriction); 
	float DF = std::sqrt(bodyA->DynamicFriction * bodyB->DynamicFriction); 
	Vector2f contactList[] = { contact1, contact2 }; 
	std::vector<Vector2f> impulses(contactCount, Vector2f{ 0,0 }); 
	std::vector<Vector2f> positionImpulses(contactCount, Vector2f{ 0,0 }); 
	std::vector<Vector2f> frictionImpulses(contactCount, Vector2f::Zero); 
	std::vector<float> jList(contactCount, 0.0f); 
	//impulses.reserve(contactCount); 
	
	for (size_t i = 0; i < contactCount; i++) 
	{ 
		Vector2f ra = contactList[i] - bodyA->position;
		Vector2f rb = contactList[i] - bodyB->position; 
		Vector2f raPerp{ -ra.y, ra.x }; 
		Vector2f rbPerp{ -rb.y, rb.x }; 
		Vector2f angularLinearVelosityA = raPerp * bodyA->getAngularVelosity(); 
		Vector2f angularLinearVelosityB = rbPerp * bodyB->getAngularVelosity(); 
		Vector2f relativeVelocity = (bodyB->linearVelocity + angularLinearVelosityB) - (bodyA->linearVelocity + angularLinearVelosityA); 
		float contactVelocityMag = math::Dot(relativeVelocity, normal); 
		bool isRestingContact = std::abs(contactVelocityMag) < RESTING_THRESHOLD && 
			collision->penetrationDepth > 0.0f; if (isRestingContact) 
		{ e = 0.0f; } 
		float restitution = e; 
		if (std::abs(contactVelocityMag) < RESTING_THRESHOLD) restitution = 0.0f; 
		float raPerpDotN = math::Dot(raPerp, normal); 
		float rbPerpDotN = math::Dot(rbPerp, normal); 
		float denom = bodyA->inverseMass + bodyB->inverseMass + (raPerpDotN * raPerpDotN) 
			* bodyA->inverseInertia + (rbPerpDotN * rbPerpDotN) * bodyB->inverseInertia; 
		float j = -contactVelocityMag; j *= (1.f + restitution); 
		j /= denom; 
		j /= contactCount; 
		jList[i] = j; 
		float bias = 0.0f; 
		if (collision->penetrationDepth > PENETRATION_SLOP) 
		{ 
			bias = BAUMGARTE * (collision->penetrationDepth - PENETRATION_SLOP); 
		} 
		float jp = -bias / denom; 
		jp /= contactCount; 
		Vector2f impulse = normal * j; 
		impulses[i] = impulse; 
		Vector2f impulsePosition = normal * jp; 
		positionImpulses[i] = impulsePosition; 
	} 
	for (size_t i = 0; i < contactCount; i++) 
	{ 
		Vector2f ra = contactList[i] - bodyA->position; 
		Vector2f rb = contactList[i] - bodyB->position; 
		Vector2f impulse = impulses[i]; 
		Vector2f positionImpulse = positionImpulses[i]; 
		bodyA->linearVelocity += -impulse * bodyA->inverseMass; 
		bodyA->setAngularVelocity(bodyA->getAngularVelosity() - math::Cross(ra, impulse) * bodyA->inverseInertia); 
		bodyB->linearVelocity += impulse * bodyB->inverseMass; 
		bodyB->setAngularVelocity(bodyB->getAngularVelosity() + math::Cross(rb, impulse) * bodyB->inverseInertia); 
		bodyA->position -= positionImpulse * bodyA->inverseMass; 
		bodyB->position += positionImpulse * bodyB->inverseMass; 
	} 
	for (size_t i = 0; i < contactCount; i++) 
	{ 
		if (collision->penetrationDepth > PENETRATION_SLOP) continue;
		Vector2f ra = contactList[i] - bodyA->position; 
		Vector2f rb = contactList[i] - bodyB->position; 
		Vector2f raPerp{ -ra.y, ra.x }; 
		Vector2f rbPerp{ -rb.y, rb.x }; 
		Vector2f angularLinearVelosityA = raPerp * bodyA->getAngularVelosity(); 
		Vector2f angularLinearVelosityB = rbPerp * bodyB->getAngularVelosity(); 
		Vector2f relativeVelocity = (bodyB->linearVelocity + angularLinearVelosityB) - (bodyA->linearVelocity + angularLinearVelosityA); 
		Vector2f tangent = relativeVelocity - normal * math::Dot(relativeVelocity, normal); 
		float tLen2 = math::Dot(tangent, tangent); 
		if (tLen2 < 1e-8f) continue; 
		tangent = math::Normalize(tangent); 
		float raPerpDotT = math::Dot(raPerp, tangent); 
		float rbPerpDotT = math::Dot(rbPerp, tangent); 
		float denom = bodyA->inverseMass + bodyB->inverseMass + (raPerpDotT * raPerpDotT) * bodyA->inverseInertia + (rbPerpDotT * rbPerpDotT) * bodyB->inverseInertia; 
		//float jt = -contactVelocityMag; 
		float jt = -math::Dot(relativeVelocity, tangent); 
		jt /= denom; 
		//jt /= contactCount; 
		float j = jList[i]; 
		Vector2f frictionImpusle = Vector2f::Zero; 
		if (std::abs(jt) <= j * SF) 
		{ 
			frictionImpusle = tangent * jt; 
		} 
		else 
		{ 
			frictionImpusle = -j * tangent * DF; 
		} 
		frictionImpulses[i] = frictionImpusle; 
	} 
	for (size_t i = 0; i < contactCount; i++) 
	{ 
		Vector2f ra = contactList[i] - bodyA->position; 
		Vector2f rb = contactList[i] - bodyB->position;
		Vector2f frictionImpusle = frictionImpulses[i]; 
		//Vector2f positionImpulse = positionImpulses[i]; 
		/*if (math::nearlyEqual(frictionImpusle.x, 0)) continue;*/ 
		/*if (bodyA->shape->type == ShapeType::Box && bodyB->shape->type == ShapeType::Box) 
		{ 
		Box* A = static_cast<Box*>(bodyA->shape); 
		Box* B = static_cast<Box*>(bodyB->shape); 
		if (std::abs(bodyA->position.x - bodyB->position.x) < min(A->width, B->width) / 2) 
		{ cout << "HERE"; continue; } }*/ 
		bodyA->linearVelocity += -frictionImpusle * bodyA->inverseMass; 
		bodyA->setAngularVelocity(bodyA->getAngularVelosity() - math::Cross(ra, frictionImpusle) * bodyA->inverseInertia); 
		bodyB->linearVelocity += frictionImpusle * bodyB->inverseMass; 
		bodyB->setAngularVelocity(bodyB->getAngularVelosity() + math::Cross(rb, frictionImpusle) * bodyB->inverseInertia); 
		//bodyA->position -= positionImpulse * bodyA->inverseMass; 
		//bodyB->position += positionImpulse * bodyB->inverseMass; 
	}
} 
void World::sortAllBodies() 
{ 
	std::sort(allBodies.begin(), allBodies.end(), [](const Body* a, const Body* b) { return a->getPosition().y > b->getPosition().y; 
	// najdonji prvi 
	}); 
} 
void World::deleteContacts() 
{ 
	contactPoints.erase(contactPoints.begin(), contactPoints.end()); 
	contacts.erase(contacts.begin(), contacts.end()); 
} 
void World::BraodPhase() 
{ 
	for (size_t i = 0; i < allBodies.size(); i++) 
	{ 
		Body* bodyA = allBodies[i]; 
		AABB aabbA = bodyA->getAABB(); 
		for (size_t j = i + 1; j < allBodies.size(); j++) 
		{ 
			Body* bodyB = allBodies[j]; 
			AABB aabbB = bodyB->getAABB(); 
			if (!Collisions::CollideAABBs(aabbA, aabbB)) 
				continue; 
			if (bodyA->IsStatic && bodyB->IsStatic) 
				continue; 
			Vector2f normal; 
			float depth; 
			if (Collisions::Collide(bodyA, bodyB, normal, depth)) 
			{ 
				Vector2f cp1, cp2; int contactCount; 
				Collisions::FindContactPoints(*bodyA, *bodyB, cp1, cp2, contactCount); 
				CollisionManifold* collision = new CollisionManifold(bodyA, bodyB, normal, depth, cp1, cp2, contactCount); 
				this->separateBodies(collision); this->contacts.push_back(collision); 
			} 
		} 
	} 
} 
void World::NarrowPhase() 
{ 
	for (auto& contact : contacts) 
	{ 
		this->angularCollisionResponseWithFriction(contact); 
	} 
} 
void World::AddBody(Body* body) 
{ 
	this->allBodies.push_back(body); 
} 
void World::RemoveBody(Body* body) 
{
	this->allBodies.erase(std::remove(this->allBodies.begin(), this->allBodies.end(), body), this->allBodies.end()); 
} 
bool World::getBody(int index, Body*& body, ShapeType type) 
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