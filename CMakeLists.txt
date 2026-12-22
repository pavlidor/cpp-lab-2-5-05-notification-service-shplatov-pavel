cmake_minimum_required(VERSION 3.16)
project(NotificationService LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCE_FILES
    src/notification.cpp
    src/lesson_relocation_notification.cpp
    src/deadline_reminder_notification.cpp
    src/notification_channel.cpp
    src/email_channel.cpp
    src/sms_channel.cpp
    src/push_channel.cpp
    src/notification_service.cpp)

add_executable(notification_demo examples/notification_demo.cpp ${SOURCE_FILES})
target_include_directories(notification_demo PRIVATE include)

add_executable(test_notification tests/test_notification.cpp ${SOURCE_FILES})
target_include_directories(test_notification PRIVATE include)

if(MSVC)
  target_compile_options(notification_demo PRIVATE /W4 /utf-8)
  target_compile_options(test_notification PRIVATE /W4 /utf-8)
else()
  target_compile_options(notification_demo PRIVATE -Wall -Wextra -Wpedantic)
  target_compile_options(test_notification PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME notification_tests COMMAND test_notification)
