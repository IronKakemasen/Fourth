#pragma once

class DirectionalLight;
class PointLight;
class SpotLight;
class RectLight;


template<typename T>
concept LightConcept =
std::same_as<T, DirectionalLight> ||
std::same_as<T, PointLight>||
std::same_as<T, SpotLight>||
std::same_as<T, RectLight>;

