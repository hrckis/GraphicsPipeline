/**
* @file TransformationComposite.h
*
* @brief Declaration of the TransformationComposite class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once
#include "Transformation.h"
#include <vector>

class TransformationComposite : public Transformation
{
public:
	TransformationComposite() = default;
	~TransformationComposite() override;

	TransformationComposite(const TransformationComposite&) = delete;
	TransformationComposite& operator=(const TransformationComposite&) = delete;

	void addTransformation(Transformation* transformation);
	glm::mat4 getMatrix() const override;

	void update(float deltaTime) override;
private:
	std::vector<Transformation*> children;
};
