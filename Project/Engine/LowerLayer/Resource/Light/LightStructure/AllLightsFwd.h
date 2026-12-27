#pragma once

class PointLight;
class DirectionalLight;

using TupleLightsConstRef =
std::tuple
<
	std::vector<std::unique_ptr<DirectionalLight>> const&,
	std::vector<std::unique_ptr<PointLight>> const&
>;