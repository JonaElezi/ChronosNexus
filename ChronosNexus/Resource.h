#pragma once
enum class ResourceType
{
    Food,
    Water,
    Energy,
    Fuel,
    Medicine,
    RareMinerals,
    ConstructionMaterials
};
struct Resource
{
    ResourceType type = ResourceType::Food;
    double quantity = 0;
    double productionRate = 0;
    double consumptionRate = 0;
    double storageCapacity = 0;
    double importance = 1;
    double minimumRequired = 0;
};