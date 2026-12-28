#pragma once

class DirectionalLight;
class PointLight;


template<typename T>
concept LightConcept =
std::same_as<T, DirectionalLight> ||
std::same_as<T, PointLight>;

