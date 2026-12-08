# Design decisions #

A place to organize my thoughts on how to organize things while still learning how Vulkan works.

#### Objects ####
 - Rarely referenced
    - Device and Physical device are exceptions because they are refered so often resource creation commands are just attached to device. 
 - Has important related methods
 - Not many instances

#### Resources ####
 - Many are created
 - Referenced heavily

#### Utilize exceptions ####
Inadvertantly created the precedent to use exceptions over return codes when implementing objects.
Resources should then be consistent and throw exceptions over returning a "0" handle or something with an invalid sentinal value
Before adding a manual exception, will Vulkan throw one or trigger a validation layer warning message? (Atleast for now)
Is the Vulkan exception descriptive enough?

#### Resource creation structure ####
Try to translate all generic enums and flags upfront, create Vulkan raii objects, then pass into pool Create method.
Struct creation at the very end is intentional. Creating the struct at the start would require defaulting raii mambers to a null pointer, implicitly indicating that they can be null when they should not.
Raii objects are always created then moved, never created in place so structure remains consistent in the case where later raii resoures depend on ones created earlier.
Create info structs declared empty at first then use Vulkan setter methods. 

#### Misc ####
Use minimal variable name abbreviations (Maybe change)
Avoid auto (Maybe change)
Implementing conditional logic? Can the logic be lifted out of the RHI? Can the sub-processes be exposed instead?
Vulkan resource structs should not store handles or backend-agnostic types, they should store vulkan pointesr or vulkan types.
Vulkan resource structs should contain all the fields in the Desc struct (for now, slim down later). 
