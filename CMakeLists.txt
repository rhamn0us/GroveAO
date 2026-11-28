cmake_minimum_required(VERSION 3.7.0)

project(AttorneyOnline VERSION 2.11.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

option(AO_BUILD_TESTS "Build test programs" ON)
option(AO_ENABLE_DISCORD_RPC "Enable Discord Rich Presence" ON)

if(ANDROID)
  set(AO_ENABLE_DISCORD_RPC OFF)
  set(AO_BUILD_TESTS OFF)
endif()

find_package(QT NAMES Qt6)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Network Widgets Concurrent WebSockets UiTools)

qt_add_executable(AttorneyOnline
  src/androidstorage.cpp
  src/androidstorage.h
  src/aoapplication.cpp
  src/cdn_characters.cpp
  src/cdn_characters.h
  src/cdn_file_engine.cpp
  src/aoapplication.h
  src/aoblipplayer.cpp
  src/aoblipplayer.h
  src/aobutton.cpp
  src/aobutton.h
  src/aocharbutton.cpp
  src/aocharbutton.h
  src/aoclocklabel.cpp
  src/aoclocklabel.h
  src/aoemotebutton.cpp
  src/aoemotebutton.h
  src/aoemotepreview.cpp
  src/aoemotepreview.h
  src/aoevidencebutton.cpp
  src/aoevidencebutton.h
  src/aoevidencedisplay.cpp
  src/aoevidencedisplay.h
  src/aoimage.cpp
  src/aoimage.h
  src/animationlayer.cpp
  src/animationlayer.h
  src/animationloader.h
  src/animationloader.cpp
  src/aomusicplayer.cpp
  src/aomusicplayer.h
  src/aopacket.cpp
  src/aopacket.h
  src/aosfxplayer.cpp
  src/aosfxplayer.h
  src/aotextarea.cpp
  src/aotextarea.h
  src/aotextboxwidgets.cpp
  src/aotextboxwidgets.h
  src/aoutils.cpp
  src/aoutils.h
  src/charselect.cpp
  src/chatlogpiece.cpp
  src/chatlogpiece.h
  src/courtroom.cpp
  src/courtroom.h
  src/datatypes.h
  src/debug_functions.cpp
  src/debug_functions.h
  src/demoserver.cpp
  src/demoserver.h
  src/discord_rich_presence.cpp
  src/discord_rich_presence.h
  src/emotes.cpp
  src/eventfilters.cpp
  src/eventfilters.h
  src/evidence.cpp
  src/file_functions.cpp
  src/file_functions.h
  src/gui_utils.h
  src/hardware_functions.cpp
  src/hardware_functions.h
  src/lobby.cpp
  src/lobby.h
  src/main.cpp
  src/network/netconnection.h
  src/network/tcpconnection.cpp
  src/network/tcpconnection.h
  src/network/websocketconnection.cpp
  src/network/websocketconnection.h
  src/networkmanager.cpp
  src/networkmanager.h
  src/options.cpp
  src/options.h
  src/packet_distribution.cpp
  src/path_functions.cpp
  src/posetags.cpp
  src/posetags.h
  src/scrolltext.cpp
  src/scrolltext.h
  src/serverdata.cpp
  src/serverdata.h
  src/text_file_functions.cpp
  src/widgets/aooptionsdialog.cpp
  src/widgets/aooptionsdialog.h
  src/widgets/direct_connect_dialog.cpp
  src/widgets/direct_connect_dialog.h
  src/widgets/server_editor_dialog.cpp
  src/widgets/server_editor_dialog.h
  data.qrc
  src/widgets/playerlistwidget.h src/widgets/playerlistwidget.cpp
  src/widgets/moderator_dialog.h src/widgets/moderator_dialog.cpp
  src/screenslidetimer.h src/screenslidetimer.cpp
  src/moderation_functions.h src/moderation_functions.cpp
  src/network/serverinfo.h src/network/serverinfo.cpp
)

if(NOT ANDROID)
  set_target_properties(AttorneyOnline PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")
endif()

if(ANDROID)
  # APNG image format (static QtApng plugin), see cmake/QtApngAndroid.cmake
  include(cmake/QtApngAndroid.cmake)
endif()

if(ANDROID)
  # BASS and OpenSSL (needed for wss://) ship per-ABI shared libraries; build-android.sh fetches them into lib/android/<abi>.
  set(AO_ANDROID_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/android/${ANDROID_ABI}")
  foreach(_bass bass bassopus)
    add_library(${_bass} SHARED IMPORTED)
    set_target_properties(${_bass} PROPERTIES IMPORTED_LOCATION "${AO_ANDROID_LIB_DIR}/lib${_bass}.so")
  endforeach()
  set_target_properties(AttorneyOnline PROPERTIES
    QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android"
    QT_ANDROID_EXTRA_LIBS "${AO_ANDROID_LIB_DIR}/libbass.so;${AO_ANDROID_LIB_DIR}/libbassopus.so;${AO_ANDROID_LIB_DIR}/libssl_3.so;${AO_ANDROID_LIB_DIR}/libcrypto_3.so"
    QT_ANDROID_VERSION_NAME "${PROJECT_VERSION}"
    QT_ANDROID_VERSION_CODE 2110)
endif()

if(WIN32)
  set_target_properties(AttorneyOnline PROPERTIES OUTPUT_NAME "GroveAO")
  if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set_property(TARGET AttorneyOnline PROPERTY WIN32_EXECUTABLE true)
    set(APP_ICON_RESOURCE_WINDOWS "${CMAKE_CURRENT_SOURCE_DIR}/data/logo-client.rc")
    target_sources(AttorneyOnline PRIVATE ${APP_ICON_RESOURCE_WINDOWS})
  endif()
endif()

# Linux avoids spaces in filenames literally forgor 
if(UNIX AND NOT APPLE AND NOT ANDROID)
  set_target_properties(AttorneyOnline PROPERTIES OUTPUT_NAME "GroveAO" SUFFIX ".bin")
endif()

target_include_directories(AttorneyOnline PRIVATE src lib)
target_link_directories(AttorneyOnline PRIVATE lib)
target_link_libraries(AttorneyOnline PRIVATE
  Qt${QT_VERSION_MAJOR}::CorePrivate
  Qt${QT_VERSION_MAJOR}::Core
  Qt${QT_VERSION_MAJOR}::Gui
  Qt${QT_VERSION_MAJOR}::Network
  Qt${QT_VERSION_MAJOR}::Widgets
  Qt${QT_VERSION_MAJOR}::Concurrent
  Qt${QT_VERSION_MAJOR}::WebSockets
  Qt${QT_VERSION_MAJOR}::UiTools
  bass
  bassopus
)

if(ANDROID)
  # Linking the static plugin target also links its generated plugin-import
  # object, so no Q_IMPORT_PLUGIN is needed in source.
  target_link_libraries(AttorneyOnline PRIVATE qapng)
endif()

if(AO_ENABLE_DISCORD_RPC)
  target_compile_definitions(AttorneyOnline PRIVATE AO_ENABLE_DISCORD_RPC)
  target_link_libraries(AttorneyOnline PRIVATE discord-rpc)
endif()

if(AO_BUILD_TESTS)
  enable_testing()
  add_subdirectory(test)
endif()

if(NOT ANDROID)
  set_target_properties(AttorneyOnline PROPERTIES
          LIBRARY_OUTPUT_DIRECTORY $<1:${CMAKE_CURRENT_LIST_DIR}/bin>
          RUNTIME_OUTPUT_DIRECTORY $<1:${CMAKE_CURRENT_LIST_DIR}/bin>)
endif()

if(APPLE)
  set(MACOSX_BUNDLE_ICON "${CMAKE_CURRENT_LIST_DIR}/data/logo-client.icns")
  target_sources(AttorneyOnline PRIVATE ${MACOSX_BUNDLE_ICON})
  set_source_files_properties(${MACOSX_BUNDLE_ICON} PROPERTIES
          MACOSX_PACKAGE_LOCATION Resources)

  set_target_properties(AttorneyOnline PROPERTIES
          OUTPUT_NAME "GroveAO"
          MACOSX_BUNDLE TRUE
          MACOSX_BUNDLE_BUNDLE_NAME "GroveAO"
          MACOSX_BUNDLE_GUI_IDENTIFIER "org.attorneyonline.AttorneyOnline.GroveAO"
          MACOSX_BUNDLE_BUNDLE_VERSION "2"
          MACOSX_BUNDLE_SHORT_VERSION_STRING "2.0"
          MACOSX_BUNDLE_ICON_FILE "logo-client.icns")

  if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/bin/imageformats/libqapng.dylib")
    add_custom_command(TARGET AttorneyOnline POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
                    "$<TARGET_BUNDLE_DIR:AttorneyOnline>/Contents/PlugIns/imageformats"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${CMAKE_CURRENT_LIST_DIR}/bin/imageformats/libqapng.dylib"
                    "$<TARGET_BUNDLE_DIR:AttorneyOnline>/Contents/PlugIns/imageformats/"
            VERBATIM)
  endif()

  if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/bin/base")
    add_custom_command(TARGET AttorneyOnline POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                    "${CMAKE_CURRENT_LIST_DIR}/bin/base"
                    "$<TARGET_BUNDLE_DIR:AttorneyOnline>/Contents/Resources/base"
            VERBATIM)
  endif()
endif()
