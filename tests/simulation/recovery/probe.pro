QT += widgets testlib
TEMPLATE = lib
CONFIG += plugin c++11
TARGET = caneda_simulation_recovery
DESTDIR = $$OUT_PWD/plugins/generic
SOURCES += probe.cpp
OTHER_FILES += probe.json
