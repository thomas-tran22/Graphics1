#include <cmath>
#include <iostream>

#include "light.h"
#include <glm/glm.hpp>
#include <glm/gtx/io.hpp>

using namespace std;

double DirectionalLight::distanceAttenuation(const glm::dvec3 &) const {
  // distance to light is infinite, so f(di) goes to 0.  Return 1.
  return 1.0;
}

glm::dvec3 DirectionalLight::shadowAttenuation(const ray &r,
                                               const glm::dvec3 &p) const {
  std::cout << "Shadow Check";
  isect i;
  glm::dvec3 dir = getDirection(p);
  ray shadowRay(p,dir,glm::dvec3(1,1,1),ray::SHADOW);
  if(scene->intersect(shadowRay,i)){ // needs to be before the light
    // check if intersected object is this light
    return glm::dvec3(0,0,0);
    
  }
  // You should implement shadow-handling code here.
  return glm::dvec3(1, 1, 1);
}

glm::dvec3 DirectionalLight::getColor() const { return color; }

glm::dvec3 DirectionalLight::getDirection(const glm::dvec3 &) const {
  return -orientation;
}

double PointLight::distanceAttenuation(const glm::dvec3 &P) const {
  // YOUR CODE HERE

  // You'll need to modify this method to attenuate the intensity
  // of the light based on the distance between the source and the
  // point P.  For now, we assume no attenuation and just return 1.0
  double distance = glm::length(position - P);
  double atten = std::min( 1.0, 1.0 /( constantTerm + linearTerm * distance + quadraticTerm * distance * distance ) );
  return atten;
}

glm::dvec3 PointLight::getColor() const { return color; }

glm::dvec3 PointLight::getDirection(const glm::dvec3 &P) const {
  return glm::normalize(position - P);
}

glm::dvec3 PointLight::shadowAttenuation(const ray &r,
                                         const glm::dvec3 &p) const {
  // YOUR CODE HERE:
  std::cout << "Shadow Check";
  isect i;
  glm::dvec3 dir = glm::normalize(position - p);
  ray shadowRay(p,dir,glm::dvec3(1,1,1),ray::SHADOW);
  if(scene->intersect(shadowRay,i)){ // needs to be before the light
    // check if intersected object is this light
    glm::dvec3 intersectPoint = shadowRay.at(i);
    if(std::abs(glm::length(position - p)) > std::abs(glm::length(intersectPoint - p))){
      return glm::dvec3(0,0,0);
    }
  }
  // You should implement shadow-handling code here.
  return glm::dvec3(1, 1, 1);
}

#define VERBOSE 0

