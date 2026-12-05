<?php

/** @generate-class-entries */

/** glslang_get_version() fills it: the library's version, and flavor (empty for a release). */
final class glslang_version_t
{
    public int $major = 0;
    public int $minor = 0;
    public int $patch = 0;
    public string $flavor = '';
}

/** Copies glslang's version into $version. */
function glslang_get_version(?glslang_version_t &$version): void {}

/** Reference-counted: each call is matched by a glslang_finalize_process(). Answers 1 on success. */
function glslang_initialize_process(): int {}

function glslang_finalize_process(): void {}

/**
 * @var int
 * @cvalue GLSLANG_STAGE_VERTEX
 */
const GLSLANG_STAGE_VERTEX = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_TESSCONTROL
 */
const GLSLANG_STAGE_TESSCONTROL = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_TESSEVALUATION
 */
const GLSLANG_STAGE_TESSEVALUATION = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_GEOMETRY
 */
const GLSLANG_STAGE_GEOMETRY = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_FRAGMENT
 */
const GLSLANG_STAGE_FRAGMENT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_COMPUTE
 */
const GLSLANG_STAGE_COMPUTE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_RAYGEN
 */
const GLSLANG_STAGE_RAYGEN = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_RAYGEN_NV
 */
const GLSLANG_STAGE_RAYGEN_NV = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_INTERSECT
 */
const GLSLANG_STAGE_INTERSECT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_INTERSECT_NV
 */
const GLSLANG_STAGE_INTERSECT_NV = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_ANYHIT
 */
const GLSLANG_STAGE_ANYHIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_ANYHIT_NV
 */
const GLSLANG_STAGE_ANYHIT_NV = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_CLOSESTHIT
 */
const GLSLANG_STAGE_CLOSESTHIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_CLOSESTHIT_NV
 */
const GLSLANG_STAGE_CLOSESTHIT_NV = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_MISS
 */
const GLSLANG_STAGE_MISS = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_MISS_NV
 */
const GLSLANG_STAGE_MISS_NV = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_CALLABLE
 */
const GLSLANG_STAGE_CALLABLE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_CALLABLE_NV
 */
const GLSLANG_STAGE_CALLABLE_NV = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_TASK
 */
const GLSLANG_STAGE_TASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_TASK_NV
 */
const GLSLANG_STAGE_TASK_NV = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_MESH
 */
const GLSLANG_STAGE_MESH = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_MESH_NV
 */
const GLSLANG_STAGE_MESH_NV = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_VERTEX_MASK
 */
const GLSLANG_STAGE_VERTEX_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_TESSCONTROL_MASK
 */
const GLSLANG_STAGE_TESSCONTROL_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_TESSEVALUATION_MASK
 */
const GLSLANG_STAGE_TESSEVALUATION_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_GEOMETRY_MASK
 */
const GLSLANG_STAGE_GEOMETRY_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_FRAGMENT_MASK
 */
const GLSLANG_STAGE_FRAGMENT_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_COMPUTE_MASK
 */
const GLSLANG_STAGE_COMPUTE_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_RAYGEN_MASK
 */
const GLSLANG_STAGE_RAYGEN_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_RAYGEN_NV_MASK
 */
const GLSLANG_STAGE_RAYGEN_NV_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_INTERSECT_MASK
 */
const GLSLANG_STAGE_INTERSECT_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_INTERSECT_NV_MASK
 */
const GLSLANG_STAGE_INTERSECT_NV_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_ANYHIT_MASK
 */
const GLSLANG_STAGE_ANYHIT_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_ANYHIT_NV_MASK
 */
const GLSLANG_STAGE_ANYHIT_NV_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_CLOSESTHIT_MASK
 */
const GLSLANG_STAGE_CLOSESTHIT_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_CLOSESTHIT_NV_MASK
 */
const GLSLANG_STAGE_CLOSESTHIT_NV_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_MISS_MASK
 */
const GLSLANG_STAGE_MISS_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_MISS_NV_MASK
 */
const GLSLANG_STAGE_MISS_NV_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_CALLABLE_MASK
 */
const GLSLANG_STAGE_CALLABLE_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_CALLABLE_NV_MASK
 */
const GLSLANG_STAGE_CALLABLE_NV_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_TASK_MASK
 */
const GLSLANG_STAGE_TASK_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_TASK_NV_MASK
 */
const GLSLANG_STAGE_TASK_NV_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_MESH_MASK
 */
const GLSLANG_STAGE_MESH_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_STAGE_MESH_NV_MASK
 */
const GLSLANG_STAGE_MESH_NV_MASK = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_SOURCE_NONE
 */
const GLSLANG_SOURCE_NONE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_SOURCE_GLSL
 */
const GLSLANG_SOURCE_GLSL = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_SOURCE_HLSL
 */
const GLSLANG_SOURCE_HLSL = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_CLIENT_NONE
 */
const GLSLANG_CLIENT_NONE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_CLIENT_VULKAN
 */
const GLSLANG_CLIENT_VULKAN = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_CLIENT_OPENGL
 */
const GLSLANG_CLIENT_OPENGL = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_NONE
 */
const GLSLANG_TARGET_NONE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_SPV
 */
const GLSLANG_TARGET_SPV = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_VULKAN_1_0
 */
const GLSLANG_TARGET_VULKAN_1_0 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_VULKAN_1_1
 */
const GLSLANG_TARGET_VULKAN_1_1 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_VULKAN_1_2
 */
const GLSLANG_TARGET_VULKAN_1_2 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_VULKAN_1_3
 */
const GLSLANG_TARGET_VULKAN_1_3 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_VULKAN_1_4
 */
const GLSLANG_TARGET_VULKAN_1_4 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_OPENGL_450
 */
const GLSLANG_TARGET_OPENGL_450 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_SPV_1_0
 */
const GLSLANG_TARGET_SPV_1_0 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_SPV_1_1
 */
const GLSLANG_TARGET_SPV_1_1 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_SPV_1_2
 */
const GLSLANG_TARGET_SPV_1_2 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_SPV_1_3
 */
const GLSLANG_TARGET_SPV_1_3 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_SPV_1_4
 */
const GLSLANG_TARGET_SPV_1_4 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_SPV_1_5
 */
const GLSLANG_TARGET_SPV_1_5 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TARGET_SPV_1_6
 */
const GLSLANG_TARGET_SPV_1_6 = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_EX_VERTEX_FRAGMENT
 */
const GLSLANG_EX_VERTEX_FRAGMENT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_EX_FRAGMENT
 */
const GLSLANG_EX_FRAGMENT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_OPT_NO_GENERATION
 */
const GLSLANG_OPT_NO_GENERATION = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_OPT_NONE
 */
const GLSLANG_OPT_NONE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_OPT_SIMPLE
 */
const GLSLANG_OPT_SIMPLE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_OPT_FULL
 */
const GLSLANG_OPT_FULL = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TEX_SAMP_TRANS_KEEP
 */
const GLSLANG_TEX_SAMP_TRANS_KEEP = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_TEX_SAMP_TRANS_UPGRADE_TEXTURE_REMOVE_SAMPLER
 */
const GLSLANG_TEX_SAMP_TRANS_UPGRADE_TEXTURE_REMOVE_SAMPLER = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_DEFAULT_BIT
 */
const GLSLANG_MSG_DEFAULT_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_RELAXED_ERRORS_BIT
 */
const GLSLANG_MSG_RELAXED_ERRORS_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_SUPPRESS_WARNINGS_BIT
 */
const GLSLANG_MSG_SUPPRESS_WARNINGS_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_AST_BIT
 */
const GLSLANG_MSG_AST_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_SPV_RULES_BIT
 */
const GLSLANG_MSG_SPV_RULES_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_VULKAN_RULES_BIT
 */
const GLSLANG_MSG_VULKAN_RULES_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_ONLY_PREPROCESSOR_BIT
 */
const GLSLANG_MSG_ONLY_PREPROCESSOR_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_READ_HLSL_BIT
 */
const GLSLANG_MSG_READ_HLSL_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_CASCADING_ERRORS_BIT
 */
const GLSLANG_MSG_CASCADING_ERRORS_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_KEEP_UNCALLED_BIT
 */
const GLSLANG_MSG_KEEP_UNCALLED_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_HLSL_OFFSETS_BIT
 */
const GLSLANG_MSG_HLSL_OFFSETS_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_DEBUG_INFO_BIT
 */
const GLSLANG_MSG_DEBUG_INFO_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_HLSL_ENABLE_16BIT_TYPES_BIT
 */
const GLSLANG_MSG_HLSL_ENABLE_16BIT_TYPES_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_HLSL_LEGALIZATION_BIT
 */
const GLSLANG_MSG_HLSL_LEGALIZATION_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_HLSL_DX9_COMPATIBLE_BIT
 */
const GLSLANG_MSG_HLSL_DX9_COMPATIBLE_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_BUILTIN_SYMBOL_TABLE_BIT
 */
const GLSLANG_MSG_BUILTIN_SYMBOL_TABLE_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_ENHANCED
 */
const GLSLANG_MSG_ENHANCED = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_ABSOLUTE_PATH
 */
const GLSLANG_MSG_ABSOLUTE_PATH = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_DISPLAY_ERROR_COLUMN
 */
const GLSLANG_MSG_DISPLAY_ERROR_COLUMN = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_MSG_LINK_TIME_OPTIMIZATION_BIT
 */
const GLSLANG_MSG_LINK_TIME_OPTIMIZATION_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_DEFAULT_BIT
 */
const GLSLANG_REFLECTION_DEFAULT_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_STRICT_ARRAY_SUFFIX_BIT
 */
const GLSLANG_REFLECTION_STRICT_ARRAY_SUFFIX_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_BASIC_ARRAY_SUFFIX_BIT
 */
const GLSLANG_REFLECTION_BASIC_ARRAY_SUFFIX_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_INTERMEDIATE_IOO_BIT
 */
const GLSLANG_REFLECTION_INTERMEDIATE_IOO_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_SEPARATE_BUFFERS_BIT
 */
const GLSLANG_REFLECTION_SEPARATE_BUFFERS_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_ALL_BLOCK_VARIABLES_BIT
 */
const GLSLANG_REFLECTION_ALL_BLOCK_VARIABLES_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_UNWRAP_IO_BLOCKS_BIT
 */
const GLSLANG_REFLECTION_UNWRAP_IO_BLOCKS_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_ALL_IO_VARIABLES_BIT
 */
const GLSLANG_REFLECTION_ALL_IO_VARIABLES_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_SHARED_STD140_SSBO_BIT
 */
const GLSLANG_REFLECTION_SHARED_STD140_SSBO_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_REFLECTION_SHARED_STD140_UBO_BIT
 */
const GLSLANG_REFLECTION_SHARED_STD140_UBO_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_BAD_PROFILE
 */
const GLSLANG_BAD_PROFILE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_NO_PROFILE
 */
const GLSLANG_NO_PROFILE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_CORE_PROFILE
 */
const GLSLANG_CORE_PROFILE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_COMPATIBILITY_PROFILE
 */
const GLSLANG_COMPATIBILITY_PROFILE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_ES_PROFILE
 */
const GLSLANG_ES_PROFILE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_SHADER_DEFAULT_BIT
 */
const GLSLANG_SHADER_DEFAULT_BIT = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_SHADER_AUTO_MAP_BINDINGS
 */
const GLSLANG_SHADER_AUTO_MAP_BINDINGS = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_SHADER_AUTO_MAP_LOCATIONS
 */
const GLSLANG_SHADER_AUTO_MAP_LOCATIONS = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_SHADER_VULKAN_RULES_RELAXED
 */
const GLSLANG_SHADER_VULKAN_RULES_RELAXED = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_RESOURCE_TYPE_SAMPLER
 */
const GLSLANG_RESOURCE_TYPE_SAMPLER = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_RESOURCE_TYPE_TEXTURE
 */
const GLSLANG_RESOURCE_TYPE_TEXTURE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_RESOURCE_TYPE_IMAGE
 */
const GLSLANG_RESOURCE_TYPE_IMAGE = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_RESOURCE_TYPE_UBO
 */
const GLSLANG_RESOURCE_TYPE_UBO = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_RESOURCE_TYPE_SSBO
 */
const GLSLANG_RESOURCE_TYPE_SSBO = UNKNOWN;

/**
 * @var int
 * @cvalue GLSLANG_RESOURCE_TYPE_UAV
 */
const GLSLANG_RESOURCE_TYPE_UAV = UNKNOWN;
