#include "Object.h"

int Object::count = 0; // Ініціалізація статичного лічильника

// Збільшення/зменшення лічильника при створенні/знищенні об'єктів
Object::Object() { count++; }
Object::Object(const Object&) { count++; }
Object::~Object() { count--; }
int Object::getCount() { return count; }