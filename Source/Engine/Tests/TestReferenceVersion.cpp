// Copyright (c) Wojciech Figat. All rights reserved.

#include "Engine/Scripting/Scripting.h"
#include "Engine/Core/Types/Version.h"
#include <ThirdParty/catch2/catch.hpp>

TEST_CASE("ReferenceVersion")
{
    SECTION("Test Same Version")
    {
        CHECK(Scripting::CheckReferenceVersion(Version(1, 4), Version(1, 4), nullptr) == 0);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 4), Version(1, 4, 0), nullptr) == 0);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 4, 0, 0), Version(1, 4), nullptr) == 0);
    }

    SECTION("Test Newer Loaded Version")
    {
        // Without CompatibleSince: the same major version
        CHECK(Scripting::CheckReferenceVersion(Version(1, 4), Version(1, 6), nullptr) == 0);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 4), Version(2, 0), nullptr) == 2);

        // With CompatibleSince of the loaded version
        const Version since15(1, 5);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 4, 2), Version(1, 5, 3), &since15) == 2);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 5), Version(1, 5, 3), &since15) == 0);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 5, 0), Version(1, 5, 3), &since15) == 0);
        const Version since18(1, 8);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 9), Version(2, 1), &since18) == 0);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 7), Version(2, 1), &since18) == 2);

        // Invalid CompatibleSince (higher than the loaded version) is ignored
        const Version since30(3, 0);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 4), Version(1, 6), &since30) == 0);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 4), Version(2, 0), &since30) == 2);
    }

    SECTION("Test Older Loaded Version")
    {
        CHECK(Scripting::CheckReferenceVersion(Version(1, 6), Version(1, 4), nullptr) == 1);
        CHECK(Scripting::CheckReferenceVersion(Version(2, 0), Version(1, 9), nullptr) == 2);
        const Version since10(1, 0);
        CHECK(Scripting::CheckReferenceVersion(Version(1, 6), Version(1, 4), &since10) == 1);
    }
}
