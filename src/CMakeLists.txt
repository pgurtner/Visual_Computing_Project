add_executable(Main
        ${CMAKE_SOURCE_DIR}/external/glad/src/glad.c
        ${CMAKE_SOURCE_DIR}/external/stb/stb_image.h

        main.cpp
        ShaderProgram.cpp
        ShaderProgram.h
        drawing/WebcamPrinter.cpp
        drawing/WebcamPrinter.h
        drawing/GeometryPrinter.cpp
        drawing/GeometryPrinter.h
        constants.h
        drawing/PoseEstimatedGeometryPrinter.cpp
        drawing/PoseEstimatedGeometryPrinter.h
        drawing/UndistortedWebcamPrinter.cpp
        drawing/UndistortedWebcamPrinter.h
        drawing/FeaturePrinter.cpp
        drawing/FeaturePrinter.h
        drawing/models/Mesh.cpp
        drawing/models/Mesh.h
        drawing/models/Model.cpp
        drawing/models/Model.h
        drawing/models/ModelPrinter.cpp
        drawing/models/ModelPrinter.h
        drawing/FeatureMatcher.cpp
        drawing/FeatureMatcher.h
)

add_executable(CameraCalibration
        camera_calibration.cpp
)

add_executable(PhoneTest
        phone_camera_test.cpp
)

add_custom_command(TARGET Main POST_BUILD # workaround for clion
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:Main>/shaders"
)

add_custom_command(TARGET Main POST_BUILD # workaround for clion
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/images"
        "$<TARGET_FILE_DIR:Main>/images"
)

add_custom_command(TARGET Main POST_BUILD # workaround for clion
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/models"
        "$<TARGET_FILE_DIR:Main>/models"
)


add_custom_command(TARGET CameraCalibration POST_BUILD # workaround for clion
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/images"
        "$<TARGET_FILE_DIR:CameraCalibration>/images"
)

add_custom_command(TARGET PhoneTest POST_BUILD # workaround for clion
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/images"
        "$<TARGET_FILE_DIR:PhoneTest>/images"
)