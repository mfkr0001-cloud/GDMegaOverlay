include(FetchContent)

FetchContent_Declare(
    discord-rpc
    GIT_REPOSITORY https://github.com/discord/discord-rpc.git
    GIT_TAG        963aa9f3e5ce81a4682c6ca3d136cddda614db33
    GIT_PROGRESS TRUE
)
message("Fetching discord-rpc")
# The upstream clangformat target parses discord-rpc's .clang-format with the
# runner's formatter and can fail independently of the mod build.
set(CLANG_FORMAT_CMD "")
FetchContent_MakeAvailable(discord-rpc)
