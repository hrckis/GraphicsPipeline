/**
* @file ResourceManager.h
*
* @brief Declaration of the ResourceManager class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once
#include <map>
#include <string>
#include "Rendering/Model.h"
#include "Rendering/ShaderProgram.h"

class ResourceManager {
public:
    void addShaderProgram(const std::string& name, ShaderProgram* program) 
    { 
        shaderPrograms[name] = program; 
    }
    void addModel(const std::string& name, Model* model) 
    { 
        models[name] = model; 
    }

    const ShaderProgram* getShaderProgram(const std::string& name) const 
    { 
        return shaderPrograms.at(name); 
    }
    const Model* getModel(const std::string& name) const 
    { 
        return models.at(name); 
    }

private:
    std::map<std::string, ShaderProgram*> shaderPrograms;
    std::map<std::string, Model*> models;
};