target_sources(${PROJECT_NAME}
	PRIVATE
		base_enemy.cpp
		flying_enemy.cpp
		jumping_enemy.cpp
		moving_platform.cpp
		mushroom.cpp
		full_box.cpp
		enemy.cpp
		mario.cpp
		money.cpp
		rolling_pickup.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
)
