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
