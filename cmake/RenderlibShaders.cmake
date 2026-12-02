include_guard(GLOBAL)

find_program(RENDERLIB_SLANGC slangc
    HINTS ENV VULKAN_SDK
    PATH_SUFFIXES bin Bin)

# renderlib_compile_shaders(<target>
#     OUTPUT_DIR <dir>
#     [SOURCE_DIR <dir>]          # globs *.vert.slang, *.frag.slang, *.comp.slang recursively
#     [SOURCES <files...>]        # explicit files, added to the glob
#     [INCLUDE_DIRS <dirs...>])
function(renderlib_compile_shaders TARGET)
    cmake_parse_arguments(ARG "" "OUTPUT_DIR;SOURCE_DIR" "SOURCES;INCLUDE_DIRS" ${ARGN})

    if(NOT RENDERLIB_SLANGC)
        message(FATAL_ERROR "slangc not found. Install the Vulkan SDK or set RENDERLIB_SLANGC.")
    endif()
    if(NOT ARG_OUTPUT_DIR)
        message(FATAL_ERROR "renderlib_compile_shaders: OUTPUT_DIR is required")
    endif()

    set(sources ${ARG_SOURCES})
    if(ARG_SOURCE_DIR)
        file(GLOB_RECURSE globbed CONFIGURE_DEPENDS
            ${ARG_SOURCE_DIR}/*.vert.slang
            ${ARG_SOURCE_DIR}/*.frag.slang
            ${ARG_SOURCE_DIR}/*.comp.slang)
        list(APPEND sources ${globbed})
    endif()

    set(include_flags)
    foreach(dir IN LISTS ARG_INCLUDE_DIRS)
        list(APPEND include_flags -I ${dir})
    endforeach()

    set(outputs)
    foreach(src IN LISTS sources)
        get_filename_component(abs_src ${src} ABSOLUTE)
        get_filename_component(stem ${abs_src} NAME_WLE)      # "triangle.vert"

        # Preserve subdirectories under SOURCE_DIR so same-named files can't collide
        set(out_dir ${ARG_OUTPUT_DIR})
        if(ARG_SOURCE_DIR)
            file(RELATIVE_PATH rel ${ARG_SOURCE_DIR} ${abs_src})
            get_filename_component(rel_dir ${rel} DIRECTORY)
            if(rel_dir)
                set(out_dir ${ARG_OUTPUT_DIR}/${rel_dir})
            endif()
        endif()
        set(out ${out_dir}/${stem}.spv)

        add_custom_command(
            OUTPUT  ${out}
            COMMAND ${CMAKE_COMMAND} -E make_directory ${out_dir}
            COMMAND ${RENDERLIB_SLANGC} ${abs_src}
                    -target spirv -profile spirv_1_5 -fvk-use-entrypoint-name
                    ${include_flags} -o ${out}
            DEPENDS ${abs_src}
            COMMENT "slangc ${stem}.slang -> ${stem}.spv"
            VERBATIM)
        list(APPEND outputs ${out})
    endforeach()

    add_custom_target(${TARGET} ALL DEPENDS ${outputs})
    set_target_properties(${TARGET} PROPERTIES RENDERLIB_OUTPUT_DIR ${ARG_OUTPUT_DIR})
endfunction()
