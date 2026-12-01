# ==================================================================================
# Caneda project
PROJECT( Caneda )

SET( PACKAGE_VERSION "0.4.0" )
SET( PACKAGE_STRING "caneda 0.4.0" )

# ==================================================================================
# Minimum libraries required

CMAKE_MINIMUM_REQUIRED( VERSION 2.8.11 )

SET( QT_MIN_VERSION 5.3.2 )
IF( CMAKE_SYSTEM_NAME STREQUAL "OHOS" )
  SET( CMAKE_POSITION_INDEPENDENT_CODE ON )
  SET( saved_package_mode "${CMAKE_FIND_ROOT_PATH_MODE_PACKAGE}" )
  SET( CMAKE_FIND_ROOT_PATH_MODE_PACKAGE BOTH )
  FIND_PACKAGE( Qt5 5.15.16 EXACT CONFIG REQUIRED COMPONENTS Widgets Svg PrintSupport
    PATHS "${CANEDA_QT_PREFIX}/lib/cmake/Qt5" NO_DEFAULT_PATH NO_CMAKE_FIND_ROOT_PATH )
  SET( CMAKE_FIND_ROOT_PATH_MODE_PACKAGE "${saved_package_mode}" )
ELSE()
  FIND_PACKAGE( Qt5Widgets ${QT_MIN_VERSION} REQUIRED )
  FIND_PACKAGE( Qt5Svg ${QT_MIN_VERSION} REQUIRED )
  FIND_PACKAGE( Qt5PrintSupport ${QT_MIN_VERSION} REQUIRED )
  FIND_PACKAGE( Qt5LinguistTools ${QT_MIN_VERSION} REQUIRED )
ENDIF()

# For Qwt
SET( CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake/Modules/" )
SET( QWT_MIN_VERSION 6.1.2 )
FIND_PACKAGE( Qwt ${QWT_MIN_VERSION} REQUIRED )

# ==================================================================================
# Configure runtime directories

SET( BASEDIR     "share/caneda/" )
SET( BINARYDIR   "bin/" )
# Shipped example projects; the HarmonyOS package places them under this path.
SET( EXAMPLESDIR "share/caneda/samples/" )
SET( DESKTOPDIR  "share/applications/" )
SET( ICONDIR     "share/icons/" )
SET( IMAGEDIR    "share/caneda/images/" )
SET( MIMEDIR     "share/mime/packages/" )
SET( LANGUAGEDIR "share/caneda/i18n/" )
SET( LIBRARYDIR  "share/caneda/libraries/" )

# ==================================================================================
# Configure files and compilation options

SET( CMAKE_AUTOMOC ON )
SET( CMAKE_AUTOUIC ON )
SET( CMAKE_INCLUDE_CURRENT_DIR ON )
SET( CMAKE_BUILD_TYPE Debug )

CONFIGURE_FILE( ${Caneda_SOURCE_DIR}/config.h.cmake ${Caneda_BINARY_DIR}/config.h )

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wno-unused-parameter")

# ==================================================================================
# Include sources directories

ADD_SUBDIRECTORY( src )
ADD_SUBDIRECTORY( images )
#ADD_SUBDIRECTORY( i18n )
ADD_SUBDIRECTORY( libraries )

# ==================================================================================
# Licence and other files

SET( MISC README.md COPYING )
INSTALL( FILES ${MISC} DESTINATION ${BASEDIR} )

SET( DESKTOPFILES caneda.desktop )
INSTALL( FILES ${DESKTOPFILES} DESTINATION ${DESKTOPDIR} )

SET( MIMEFILES caneda.xml )
INSTALL( FILES ${MIMEFILES} DESTINATION ${MIMEDIR} )
