include("C:/qt_projects/mini_paint/build/Desktop_Qt_6_11_1_MinGW_64_bit-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/mini_paint-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "C:/qt_projects/mini_paint/build/Desktop_Qt_6_11_1_MinGW_64_bit-Debug/mini_paint.exe"
    GENERATE_QT_CONF
)
