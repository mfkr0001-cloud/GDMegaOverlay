include(FetchContent)

FetchContent_Declare(
    gdr
    GIT_REPOSITORY https://github.com/maxnut/GDReplayFormat.git
    GIT_TAG        4950cc287aaf12d4a92a6bd967aa664d4846d760
    GIT_PROGRESS TRUE
)
message("Fetching gdr")
FetchContent_MakeAvailable(gdr)

# GDReplayFormat adds a native test executable and runs it after linking.
# During Android/iOS cross-builds this executable targets a non-host platform
# and cannot run on the GitHub Actions runner. The mod only needs libGDR, so
# keep the test out of the default build.
if((ANDROID OR IOS OR CMAKE_SYSTEM_NAME STREQUAL "iOS") AND TARGET libGDR_test)
    set_property(TARGET libGDR_test PROPERTY EXCLUDE_FROM_ALL TRUE)
    set_property(TARGET libGDR_test PROPERTY EXCLUDE_FROM_DEFAULT_BUILD TRUE)
endif()
