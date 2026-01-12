#include "World.h"
#include "Body.h"

const float World::MinBodySize = 0.01f * 0.01f;
const float World::MaxBodySize = 1000.f * 1000.f;

const float World::MinDensity = 0.5f;	 // g/cm³
const float World::MaxDensity = 21.4f;	 // g/cm³