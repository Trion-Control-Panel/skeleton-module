# ArgusCore module — Skeleton
# Copy this file into your module directory unchanged.
# Change NAME to match your module (PascalCase). The build system will
# expect a C++ function void Add<NAME>Scripts() to be defined in your source.
#
# Requires: ArgusCore (TrinityCore Legion 7.3.5 fork)
# Build via:  cmake -DARGUS_EXTRA_MODULE_DIRS="<path_to_this_dir>" <ArgusCore_source>

include(AddModule)

add_argus_module(NAME "Skeleton")
