// TestToolManifest.cpp
//------------------------------------------------------------------------------

// Includes
//------------------------------------------------------------------------------
#include "FBuildTest.h"

#include "Tools/FBuild/FBuildCore/Helpers/ToolManifest.h"

#include "Core/Strings/AStackString.h"

// TestToolManifest
//------------------------------------------------------------------------------
TEST_GROUP( TestToolManifest, FBuildTest )
{
};

//------------------------------------------------------------------------------
TEST_CASE( TestToolManifest, GetMirroredPath )
{
#define DOCHECK( path, expectedRoot, expectedMirroredPath ) \
    do { \
        AStackString root; \
        AStackString mirroredPath; \
        TEST_ASSERT( ToolManifest::GetMirroredPath( AStackString( path ), root, mirroredPath ) ); \
        TEST_ASSERTM( root == expectedRoot, "Expected: %s\nGot     : %s", expectedRoot, root.Get() ); \
        TEST_ASSERTM( mirroredPath == expectedMirroredPath, "Expected: %s\nGot     : %s", expectedMirroredPath, mirroredPath.Get() ); \
    } while ( false )

#define DOCHECK_NOT_MIRRORED( path ) \
    do { \
        AStackString root; \
        AStackString mirroredPath; \
        TEST_ASSERT( ToolManifest::GetMirroredPath( AStackString( path ), root, mirroredPath ) == false ); \
    } while ( false )

#if defined( __WINDOWS__ )
    DOCHECK( "C:\\dir\\file.cpp", "C:\\", "C\\dir\\file.cpp" );
    DOCHECK( "d:\\dir\\folder\\", "d:\\", "d\\dir\\folder\\" );
    DOCHECK( "C:\\",              "C:\\", "C\\" );

    DOCHECK_NOT_MIRRORED( "C:" );
    DOCHECK_NOT_MIRRORED( "dir\\file.cpp" );
    DOCHECK_NOT_MIRRORED( "C:file.cpp" );
    DOCHECK_NOT_MIRRORED( "\\\\server\\share\\file.cpp" );
#else
    DOCHECK( "/dir/file.cpp",       "/",        "dir/file.cpp" );
    DOCHECK( "/dir/folder/",        "/",        "dir/folder/" );

    DOCHECK_NOT_MIRRORED( "dir/file.cpp" );
#endif

#undef DOCHECK_NOT_MIRRORED
#undef DOCHECK
}

//------------------------------------------------------------------------------
