#ifndef _ECS_H
#define _ECS_H

#include <unordered_map>
#include <iostream>
#include <cstdint>
#include <vector>
#include <memory>
#include <bitset>
#include <tuple>
#include <stack>
#include <set>

/////////////////////////////// COMPONENTS DECLARATION ////////////////////////////////

using ComponentID = std::uint8_t; // Component ids
const std::uint8_t MAX_COMPONENTS = 32;

//////////////////////////////// ENTITIES DECLARATION ////////////////////////////////

using EntityID = std::uint32_t; // Entity Ids
using Signature = std::bitset<MAX_COMPONENTS>;
const std::uint32_t MAX_ENTITIES = 5000;

///////////////////////////////// SYSTEMS DECLARATION /////////////////////////////////

using ScheduleID = std::uint32_t;

struct System {
    std::size_t schedule = 1;
	std::set<EntityID> entities;
    virtual void run() = 0;
    /// @brief Only use if you create your own pointers inside of the System resources are handled automatically
    virtual void cleanup() {};
};

///////////////////////////////// PLUGINS DECLARATION /////////////////////////////////

struct Plugin {
    virtual void setup() = 0;
    /// @brief Only use if you create your own pointers inside of the Plugin resources are handled automatically
    virtual void cleanup() {};
};

/////////////////////////////////// ECS VARIABLES /////////////////////////////////////

/// @brief map system names to their signature
std::unordered_map<const char*, Signature> ecs_system_signatures{};
/// @brief map system names to their position in the system_vector
std::unordered_map<const char*, std::size_t> ecs_systems{};
/// @brief store system pointers
std::vector<void*> ecs_systems_vector{};
/// @brief maps schedule name to schedule id
std::unordered_map<const char*, ScheduleID> ecs_system_schedules{};
/// @brief number of active schedules
ScheduleID schedulecount = 0;

/// @brief map plugin names to plugin pointers
std::unordered_map<const char*, void*> ecs_plugins;
/// @brief map resources names to void* to the resource
std::unordered_map<const char*, void*> ecs_resources;

/// @brief stack containing the available entity ids
std::stack<EntityID> ecs_available_entities_stack{};
/// @brief array containing all entity component signatures
Signature ecs_entity_signatures[MAX_ENTITIES];


class IComponentArray {
public:
	virtual ~IComponentArray() = default;
	virtual void entity_destroyed(EntityID entity) = 0;
    virtual void cleanup() {};
};

template<typename COMPONENTTYPE>
struct ComponentArray : IComponentArray {
    // The packed array of components (of generic type T),
	// set to a specified maximum amount, matching the maximum number
	// of entities allowed to exist simultaneously, so that each entity
	// has a unique spot.
    // std::array<COMPONENTTYPE,MAX_ENTITIES> mComponentArray;
    COMPONENTTYPE *mComponentArray[MAX_ENTITIES];
    // Map from an entity ID to an array index.
	std::unordered_map<EntityID, size_t> mEntityToIndexMap;
	// Map from an array index to an entity ID.
	std::unordered_map<size_t, EntityID> mIndexToEntityMap;
    // Total size of valid entries in the array.
	size_t mSize;

    void insert_data(EntityID entity, COMPONENTTYPE *component) {

		// Put new entry at end and update the maps
		size_t newIndex = mSize;
		mEntityToIndexMap[entity] = newIndex;
		mIndexToEntityMap[newIndex] = entity;
		mComponentArray[newIndex] = component;
		++mSize;
    }

    void remove_data(EntityID entity) {

		// Copy element at end into deleted element's place to maintain density
		size_t indexOfRemovedEntity = mEntityToIndexMap[entity];
		size_t indexOfLastElement = mSize - 1;
		mComponentArray[indexOfRemovedEntity] = mComponentArray[indexOfLastElement];

		// Update map to point to moved spot
		EntityID entityOfLastElement = mIndexToEntityMap[indexOfLastElement];
		mEntityToIndexMap[entityOfLastElement] = indexOfRemovedEntity;
		mIndexToEntityMap[indexOfRemovedEntity] = entityOfLastElement;

		mEntityToIndexMap.erase(entity);
		mIndexToEntityMap.erase(indexOfLastElement);

		--mSize;
    }

    COMPONENTTYPE* get_data(EntityID entity) {
		// Return a reference to the entity's component
		return mComponentArray[mEntityToIndexMap[entity]];
        
    }

    void entity_destroyed(EntityID entity) override {
		if (mEntityToIndexMap.find(entity) != mEntityToIndexMap.end()) {
			// Remove the entity's component if it existed
			remove_data(entity);
		}
	}

    void cleanup() override {
        for (COMPONENTTYPE *component : mComponentArray) {
            delete component;
        }
    }
};

std::unordered_map<const char*, ComponentID> ecs_component_types{};
std::unordered_map<const char*, std::shared_ptr<IComponentArray>> ecs_component_array{};
static std::uint8_t ecs_component_count = 0;

//////////////////////////////////// DECLARATIONS ////////////////////////////////////

void ecs_entity_set_signature(EntityID entity, Signature signature);
Signature ecs_entity_get_signature(EntityID entity);

template<typename SCHEDULE>
void ecs_add_system_schedule();

////////////////////////////////////// ECS SETUP //////////////////////////////////////

/// @brief SETUP schedule
struct SETUP {};

/// @brief UPDATE schedule
struct UPDATE {};

/// @brief ONEXIT schedule
struct ONEXIT {};

void ecs_setup() {
    for (EntityID entity = 0; entity < MAX_ENTITIES; ++entity) ecs_available_entities_stack.push(entity);
    ecs_add_system_schedule<SETUP>();
    ecs_add_system_schedule<UPDATE>();
    ecs_add_system_schedule<ONEXIT>();
}

/////////////////////////////////// COMPONENTS IMPL ///////////////////////////////////

template<typename COMPONENTTYPE>
std::shared_ptr<ComponentArray<COMPONENTTYPE>> ecs_get_component_array() {
    const char* typeName = typeid(COMPONENTTYPE).name();

    return std::static_pointer_cast<ComponentArray<COMPONENTTYPE>>(ecs_component_array[typeName]);
}

/// @brief get the array containing all component of the same type
template<typename COMPONENTTYPE>
void ecs_register_component() {
    const char* typeName = typeid(COMPONENTTYPE).name();

    if (ecs_component_types.find(typeName) != ecs_component_types.end()) {
        std::cout << "WARNING: component " << typeName << " already exist.\n";
        return;
    }

    std::cout << "registering component: " << typeName << "\n";

    ecs_component_types.insert({typeName, ecs_component_count});
    ecs_component_array.insert({typeName, std::make_shared<ComponentArray<COMPONENTTYPE>>()});

    ecs_component_count++;
}

template<typename COMPONENTTYPE>
ComponentID ecs_get_component_type() {
    const char* typeName = typeid(COMPONENTTYPE).name();

    if (ecs_component_types.find(typeName) == ecs_component_types.end()) {
        ecs_register_component<COMPONENTTYPE>();
    }

    return ecs_component_types[typeName];
}

template<typename COMPONENTTYPE>
COMPONENTTYPE* ecs_add_component(EntityID entity) {
    const char* typeName = typeid(COMPONENTTYPE).name();

    if (ecs_component_types.find(typeName) == ecs_component_types.end()) {
        ecs_register_component<COMPONENTTYPE>();
    }

    ecs_get_component_array<COMPONENTTYPE>()->insert_data(entity,new COMPONENTTYPE());
    auto signature = ecs_entity_get_signature(entity);
    
    signature.set(ecs_get_component_type<COMPONENTTYPE>(),true);
    ecs_entity_set_signature(entity,signature);
    return ecs_get_component_array<COMPONENTTYPE>()->get_data(entity);
}

// template<typename COMPONENTTYPE>
// void ecs_remove_component(EntityID entity) {
//     ecs_get_component_array<COMPONENTTYPE>()->remove_data(entity);

//     auto signature = ecs_entity_get_signature(entity);
//     signature.set(ecs_get_component_type<COMPONENTTYPE>(),false);
//     ecs_entity_set_signature(entity,signature);
// }

template<typename COMPONENTTYPE>
COMPONENTTYPE* ecs_get_component(EntityID entity) {
    return ecs_get_component_array<COMPONENTTYPE>()->get_data(entity);
}

/////////////////////////////////// ENTITIES IMPL ///////////////////////////////////

EntityID ecs_add_entity() {
    EntityID id = ecs_available_entities_stack.top();
    ecs_available_entities_stack.pop();
    return id;
}

inline void ecs_remove_entity(EntityID entity) {
    ecs_available_entities_stack.push(entity);
    ecs_entity_signatures[entity].reset();

    // Notify each systems that an entity has been destroyed
    for (auto const& pair : ecs_systems) {
        System* system = (System *)ecs_systems_vector[pair.second];
        system->entities.erase(entity);
    }

    // Notify each component array that an entity has been destroyed
    for (auto const& pair : ecs_component_array) {

        auto const& component = pair.second;

        component->entity_destroyed(entity);
    }
}

void ecs_entity_set_signature(EntityID entity,Signature entitySignature) {
    ecs_entity_signatures[entity] = entitySignature;
}

void ecs_entity_update_signature(EntityID entity) {
    // Notify each system that an entity's signature changed
    for (auto const& pair : ecs_systems) {
        
        auto const& systemtype = pair.first;
        System* system = (System *)ecs_systems_vector[pair.second];
        auto const& systemSignature = ecs_system_signatures[systemtype];
        auto const& entitySignature = ecs_entity_signatures[entity];

        // std::cout << "entity signature is "<< entitySignature <<"\n";
        // std::cout << "system signature is "<< systemSignature <<"\n";
        // std::cout << "checksum signature is "<< (entitySignature & systemSignature) <<"\n";

        if (((entitySignature & systemSignature) == systemSignature) && (systemSignature != 0)) {
            // Entity signature matches system signature - insert into set
            system->entities.insert(entity);
            // std::cout << "added entity: " << entity << " to system: " << systemtype << "\n";
        } else {
            // Entity signature does not match system signature - erase from set
            system->entities.erase(entity);
            // std::cout << "removed entity: " << entity << " from system: " << systemtype << "\n";
        }
    }
}

Signature ecs_entity_get_signature(EntityID entity) {
	return ecs_entity_signatures[entity];
}


/////////////////////////////////// SYSTEMS IMPL ///////////////////////////////////

template<typename SYSTEM>
SYSTEM* ecs_add_system() {
    const char* typeName = typeid(SYSTEM).name();

    ecs_system_signatures[typeName].reset();

    ecs_systems_vector.push_back((void*)new SYSTEM());
    ecs_systems.insert({typeName, ecs_systems_vector.size() -1});
    return (SYSTEM*)ecs_systems_vector[ecs_systems[typeName]];
}

template<typename SYSTEM,typename COMPONENT0,typename... COMPONENT1TON>
SYSTEM* ecs_add_system() {
    const char* typeName = typeid(SYSTEM).name();

    ecs_system_signatures[typeName].set(ecs_get_component_type<COMPONENT0>());
    (ecs_system_signatures[typeName].set(ecs_get_component_type<COMPONENT1TON>()), ...);
    
    ecs_systems_vector.push_back((void*)new SYSTEM());
    ecs_systems.insert({typeName, ecs_systems_vector.size() -1});
    return (SYSTEM*)ecs_systems_vector[ecs_systems[typeName]];
}

template<typename SYSTEM>
void ecs_remove_system() {
    const char* typeName = typeid(SYSTEM).name();

    ecs_system_signatures[typeName].reset();

    std::size_t index = ecs_systems[typeName];
    ecs_systems.erase(typeName);
    ecs_systems_vector[index] = 0;
}

template<typename SYSTEM,typename SCHEDULE>
void ecs_change_system_schedule() {
    const char* systemTypeName = typeid(SYSTEM).name();
    const char* scheduleTypeName = typeid(SCHEDULE).name();

    ((SYSTEM*)ecs_systems_vector[ecs_systems[systemTypeName]])->schedule = ecs_system_schedules[scheduleTypeName];
}

template<typename SCHEDULE>
void ecs_add_system_schedule() {
    const char* typeName = typeid(SCHEDULE).name();

    if (ecs_resources.find(typeName) == ecs_resources.end()) std::cout << "OUT: Added system schedule " << typeName << ".\n";

    ecs_system_schedules.insert({typeName, schedulecount});
    schedulecount++;
}

/// @brief run all system with no schedules or update schedule
void ecs_run_systems() {
    constexpr ScheduleID updateScheduleID = 1;

    for (auto const& systemPointer : ecs_systems_vector) {
        System* system = (System *)systemPointer;
        if (system->schedule == updateScheduleID) system->run();
    }
}

/// @brief run all system in in order of addition with the that have the given schedule
template<typename SCHEDULE>
void ecs_run_systems() {
    const char* typeName = typeid(SCHEDULE).name();
    const ScheduleID scheduleId = ecs_system_schedules[typeName];

    for (auto const& system : ecs_systems_vector) {
        if (((System*)system)->schedule == scheduleId) ((System*)system)->run();
    }
}

/////////////////////////////////// PLUGINS IMPL ///////////////////////////////////

template<typename PLUGIN>
PLUGIN* ecs_add_plugin() {
    const char* typeName = typeid(PLUGIN).name();
    
    ecs_plugins.insert({typeName, (void *)new PLUGIN()});
    ((PLUGIN*)ecs_plugins[typeName])->setup();
    return (PLUGIN*)ecs_plugins[typeName];
}

template<typename PLUGIN>
void ecs_remove_plugin() {
    const char* typeName = typeid(PLUGIN).name();
    
    ecs_plugins.erase(typeName);
}

////////////////////////////////// RESOURCES IMPL //////////////////////////////////

template<typename RESOURCE>
RESOURCE* ecs_add_resource() {
    const char* typeName = typeid(RESOURCE).name();
    
    if (ecs_resources.find(typeName) != ecs_resources.end()) {
        return (RESOURCE *)ecs_resources[typeName];
    }

    std::cout << "OUT: resource " << typeName << " added.\n";
    
    ecs_resources.insert({typeName, (void *)new RESOURCE()});
    return (RESOURCE *)ecs_resources[typeName];
}

template<typename RESOURCE>
void ecs_remove_resource() {
    const char* typeName = typeid(RESOURCE).name();
    
    ecs_resources.erase(typeName);
}

template<typename RESOURCE>
RESOURCE* ecs_get_resource() {
    const char* typeName = typeid(RESOURCE).name();

    if (ecs_resources.find(typeName) == ecs_resources.end()) {
        std::cout << "WARNING: resource " << typeName << " does not exist. Creating resource...\n";
        ecs_add_resource<RESOURCE>();
    }

    return (RESOURCE*)ecs_resources[typeName];
}


///////////////////////////////////// CLEANUP /////////////////////////////////////

void ecs_cleanup() {
    // for (auto const& pair : ecs_resources) {
    //     auto const& resource = pair.second;
    //     delete resource;
    // }

    for (auto const& system : ecs_systems_vector) {
        ((System*)system)->cleanup();
    }

    for (auto const& pair : ecs_plugins) {
        auto const *plugin = pair.second;
        ((Plugin*)plugin)->cleanup();
    }
    
    for (auto const pair : ecs_component_array) {
        auto const& carray = pair.second;
        carray->cleanup();
    }
}

#endif