cmake_minimum_required(VERSION 3.15)
project(SpaceWars)

# CHANGED: Capitalized the component names so SFML 3 recognizes them!
find_package(SFML COMPONENTS Graphics Window System Audio REQUIRED)

add_executable(SpaceWars
    main.cpp
    src/Bullet.cpp
    src/EnemyShip.cpp
    src/ship.cpp
    src/Game.cpp

    )

target_link_libraries(SpaceWars PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/laser.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/laser.wav"
)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/boom.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/boom.wav"
)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/bullet_hit.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/bullet_hit.wav"
)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/impact.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/impact.wav"
)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/deflect.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/deflect.wav"
)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/coreExplosion.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/coreExplosion.wav"
)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/idle.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/idle.wav"
)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/thrust.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/thrust.wav"
)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/boost.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/boost.wav"
)

add_custom_command(TARGET SpaceWars POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/ray.wav"
    "$<TARGET_FILE_DIR:SpaceWars>/ray.wav"
)