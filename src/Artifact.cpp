#include "Artifact.hpp"
#include <iostream>

Artifact::Artifact(std::string newName, int newFloorNumber, std::string iconFile, std::string newDescription){
    name = newName;
    floorNumber = newFloorNumber;
    description = newDescription;

    if (icon.loadFromFile("assets/items/" + iconFile) == false){
        std::cout << "Could not load the picture " << iconFile << std::endl;
    }
}

std::string Artifact::getName() const{ 
    return name;}

int Artifact::getFloorNumber() const{ 
    return floorNumber;
}

std::string Artifact::getDescription() const{
    return description;
}

const sf::Texture& Artifact::getIcon() const{
    return icon;
}
