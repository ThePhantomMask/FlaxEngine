// Copyright (c) Wojciech Figat. All rights reserved.

using System.Text.Json;
using NUnit.Framework;

namespace Flax.Build.Tests
{
    [TestFixture]
    public class TestBuildTargetInfo
    {
        private static JsonElement Serialize(string compatibleSince, string referenceCompatibleSince)
        {
            var info = new Builder.BuildTargetInfo
            {
                Name = "GameTarget",
                Platform = "Windows",
                Architecture = "x64",
                Configuration = "Development",
                Version = "1.5.3",
                CompatibleSince = compatibleSince,
                BinaryModules = new Builder.BuildTargetBinaryModuleInfo[0],
                References = new[]
                {
                    new Builder.BuildTargetReferenceInfo
                    {
                        ProjectPathProcessed = "$(ProjectPath)/Plugins/Shared/Shared.flaxproj",
                        PathProcessed = "$(ProjectPath)/Plugins/Shared/Binaries/SharedTarget.Build.json",
                        Version = "2.1",
                        CompatibleSince = referenceCompatibleSince,
                    },
                },
            };
            return JsonDocument.Parse(info.Serialize()).RootElement;
        }

        [Test]
        public void TestVersions()
        {
            var json = Serialize("1.5", "2.0");
            Assert.AreEqual("1.5.3", json.GetProperty("Version").GetString());
            Assert.AreEqual("1.5", json.GetProperty("CompatibleSince").GetString());
            var reference = json.GetProperty("References")[0];
            Assert.AreEqual("2.1", reference.GetProperty("Version").GetString());
            Assert.AreEqual("2.0", reference.GetProperty("CompatibleSince").GetString());
        }

        [Test]
        public void TestMissingCompatibleSince()
        {
            // CompatibleSince is omitted when not specified
            var json = Serialize(null, null);
            Assert.AreEqual("1.5.3", json.GetProperty("Version").GetString());
            Assert.IsFalse(json.TryGetProperty("CompatibleSince", out _));
            var reference = json.GetProperty("References")[0];
            Assert.AreEqual("2.1", reference.GetProperty("Version").GetString());
            Assert.IsFalse(reference.TryGetProperty("CompatibleSince", out _));
        }
    }
}
