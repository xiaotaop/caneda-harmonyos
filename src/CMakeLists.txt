INCLUDE_DIRECTORIES(
  ${CMAKE_BINARY_DIR}

  ${CMAKE_SOURCE_DIR}/src
  ${CMAKE_SOURCE_DIR}/src/dialogs
  ${CMAKE_SOURCE_DIR}/src/paintings
  ${CMAKE_SOURCE_DIR}/src/tools

  ${CMAKE_BINARY_DIR}/src/dialogs
  ${CMAKE_BINARY_DIR}/src/paintings
  ${CMAKE_BINARY_DIR}/src/tools

  ${QWT_INCLUDE_DIR}
)

ADD_SUBDIRECTORY( dialogs )
ADD_SUBDIRECTORY( paintings )
ADD_SUBDIRECTORY( tools )

SET( CANEDA_SRCS
  actionmanager.cpp chartitem.cpp chartscene.cpp chartview.cpp component.cpp
  documentviewmanager.cpp fileformats.cpp folderbrowser.cpp global.cpp
  graphicsitem.cpp graphicsscene.cpp graphicsview.cpp icontext.cpp
  idocument.cpp iview.cpp library.cpp main.cpp mainwindow.cpp
  modelviewhelpers.cpp port.cpp portsymbol.cpp project.cpp property.cpp
  settings.cpp sidebarchartsbrowser.cpp sidebaritemsbrowser.cpp
  sidebartextbrowser.cpp statehandler.cpp syntaxhighlighters.cpp tabs.cpp
  textedit.cpp undocommands.cpp wire.cpp xmlutilities.cpp
)

IF( CMAKE_SYSTEM_NAME STREQUAL "OHOS" )
  SET( HARMONYOS_BRAND_DIR "${CMAKE_SOURCE_DIR}/platform/harmonyos/brand" )
  SET_PROPERTY( DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${HARMONYOS_BRAND_DIR}/name.txt" )
  FILE( STRINGS "${HARMONYOS_BRAND_DIR}/name.txt" CANEDA_HARMONYOS_DISPLAY_NAME ENCODING UTF-8 )
  CONFIGURE_FILE( "${HARMONYOS_BRAND_DIR}/name.h.in" "${CMAKE_CURRENT_BINARY_DIR}/harmonyos_brand.h" @ONLY )
  QT5_ADD_RESOURCES( HARMONYOS_BRAND_RESOURCES "${HARMONYOS_BRAND_DIR}/app.qrc" )
  ADD_LIBRARY( caneda SHARED ${CANEDA_SRCS} ${HARMONYOS_BRAND_RESOURCES} )
ELSE()
  ADD_EXECUTABLE( caneda ${CANEDA_SRCS} )
ENDIF()

TARGET_LINK_LIBRARIES( caneda
  Qt5::Widgets
  Qt5::Svg
  Qt5::PrintSupport
  ${QWT_LIBRARIES}
  dialogs
  paintings
  tools
)

SET( CANEDA_NGSPICE_STAGE "" CACHE PATH "Directory containing sharedspice.h and libngspice" )
IF( CANEDA_NGSPICE_STAGE )
  IF( CMAKE_SYSTEM_NAME STREQUAL "OHOS" )
    FIND_PACKAGE( Qt5Concurrent 5.15.16 EXACT CONFIG REQUIRED
      PATHS "${CANEDA_QT_PREFIX}/lib/cmake/Qt5Concurrent" NO_DEFAULT_PATH NO_CMAKE_FIND_ROOT_PATH )
    TARGET_COMPILE_DEFINITIONS( caneda PRIVATE CANEDA_OHOS )
  ELSE()
    FIND_PACKAGE( Qt5Concurrent REQUIRED )
  ENDIF()
  SET( CANEDA_NGSPICE_LIBRARY "${CANEDA_NGSPICE_STAGE}/libngspice.so" )
  IF( NOT EXISTS "${CANEDA_NGSPICE_LIBRARY}" OR NOT EXISTS "${CANEDA_NGSPICE_STAGE}/sharedspice.h" )
    MESSAGE( FATAL_ERROR "CANEDA_NGSPICE_STAGE needs libngspice and sharedspice.h" )
  ENDIF()
  TARGET_SOURCES( caneda PRIVATE ngspicesimulation.cpp )
  TARGET_INCLUDE_DIRECTORIES( caneda PRIVATE "${CANEDA_NGSPICE_STAGE}" )
  TARGET_COMPILE_DEFINITIONS( caneda PRIVATE CANEDA_EMBEDDED_NGSPICE )
  TARGET_LINK_LIBRARIES( caneda Qt5::Concurrent "${CANEDA_NGSPICE_LIBRARY}" )
ENDIF()

INSTALL( TARGETS caneda DESTINATION ${BINARYDIR} )
