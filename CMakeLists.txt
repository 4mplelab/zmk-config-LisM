# LisM config as a Zephyr module (see zephyr/module.yml).

if(CONFIG_ZMK_ZEROSHIFT)
  target_sources(app PRIVATE src/zeroshift/modules.c src/zeroshift/modules_relay.c)
  if(CONFIG_ZMK_ZEROSHIFT_STUDIO)
    generate_inc_file_for_target(app ${CMAKE_CURRENT_SOURCE_DIR}/config/zeroshift.json
                                 ${CMAKE_CURRENT_BINARY_DIR}/descriptor.inc --format=literal)
    target_include_directories(app PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
    target_sources(app PRIVATE src/zeroshift/modules_rpc.c)
  endif()
endif()

# Default tap dances (lism,runtime-tapdance-default), made in the runtime tap dance module on first start.
if(CONFIG_ZMK_RUNTIME_TAPDANCE AND NOT LISM_NO_TAPDANCE_DEFAULTS AND ((NOT CONFIG_ZMK_SPLIT) OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
  target_sources(app PRIVATE src/tapdance/defaults.c)
endif()

# ZMK calls key event listeners in link order, and modules are linked before ZMK's own sources. That puts
# runtime-combo and runtime-tapdance before the hold-tap, while ZMK's own combos and tap dances come after
# it. Then a combo / tap dance key pressed while &mt or &lt is undecided is held back before the hold-tap
# sees it, and &mt / &lt decide later than with the keymap combos LisM had. Once ZMK's sources are in,
# put them where ZMK's own ones are: right after src/combo.c (after the hold-tap, before keymap.c).
function(lism_runtime_after_hold_tap)
  get_property(sources TARGET app PROPERTY SOURCES)
  # In ZMK's order: combos, then tap dances.
  set(combo "")
  set(tapdance "")
  foreach(src IN LISTS sources)
    if(src MATCHES "zmk-feature-runtime-combo/src/runtime_combo/runtime_combo\\.c$")
      set(combo ${src})
    elseif(src MATCHES "zmk-feature-runtime-tapdance/src/runtime_tapdance/runtime_tapdance\\.c$")
      set(tapdance ${src})
    endif()
  endforeach()
  set(moved ${combo} ${tapdance})
  if(NOT moved)
    return()
  endif()
  list(REMOVE_ITEM sources ${moved})
  list(FIND sources ${APPLICATION_SOURCE_DIR}/src/combo.c at)
  if(at EQUAL -1)
    list(FIND sources src/combo.c at)
  endif()
  if(at EQUAL -1)
    message(FATAL_ERROR "zmk-config-LisM: ZMK's src/combo.c not found; cannot place runtime combos / tap dances after the hold-tap.")
  endif()
  math(EXPR at "${at} + 1")
  list(INSERT sources ${at} ${moved})
  set_property(TARGET app PROPERTY SOURCES ${sources})
endfunction()
cmake_language(DEFER DIRECTORY ${APPLICATION_SOURCE_DIR} CALL lism_runtime_after_hold_tap)

# The firmware version Keeb Studio shows (zmk-feature-device-info's ZMK_CONFIG_BUILD_VERSION). device-info
# takes it from `git describe` of the config directory, but ZMK's GitHub workflow copies that directory
# without .git (this repository is a Zephyr module), so release builds had none. Set it at the end:
#   - LISM_FW_VERSION when given (local builds: -DLISM_FW_VERSION=v2.1.2-dev, the version being made);
#   - the tag name on a GitHub tag build (a release);
#   - otherwise device-info's own value.
set(LISM_FW_VERSION "" CACHE STRING "Firmware version to report (local builds), e.g. v2.1.2-dev")
function(lism_fw_version)
  if(NOT CONFIG_ZMK_DEVICE_INFO_STUDIO_RPC)
    return() # no device-info here (e.g. the peripheral half)
  endif()
  set(version "${LISM_FW_VERSION}")
  if(NOT version AND "$ENV{GITHUB_REF_TYPE}" STREQUAL "tag")
    set(version "$ENV{GITHUB_REF_NAME}")
  endif()
  if(NOT version)
    return()
  endif()
  get_property(defs TARGET app PROPERTY COMPILE_DEFINITIONS)
  list(FILTER defs INCLUDE REGEX "^ZMK_CONFIG_BUILD_VERSION=")
  if(NOT defs)
    message(WARNING "zmk-config-LisM: ZMK_CONFIG_BUILD_VERSION (zmk-feature-device-info) not found; firmware version ${version} not set.")
    return()
  endif()
  get_property(defs TARGET app PROPERTY COMPILE_DEFINITIONS)
  list(FILTER defs EXCLUDE REGEX "^ZMK_CONFIG_BUILD_VERSION=")
  list(APPEND defs "ZMK_CONFIG_BUILD_VERSION=\"${version}\"")
  set_property(TARGET app PROPERTY COMPILE_DEFINITIONS ${defs})
  message(STATUS "zmk-config-LisM: firmware version ${version}")
endfunction()
cmake_language(DEFER DIRECTORY ${APPLICATION_SOURCE_DIR} CALL lism_fw_version)
