using FlaUI.Core;
using FlaUI.Core.AutomationElements;
using FlaUI.UIA3;
using NUnit.Framework;

namespace ColorCopUITests;

public abstract class ColorCopFixture
{
    private Application? application;
    private UIA3Automation? automation;
    protected Window Window { get; private set; } = null!;

    [SetUp]
    public void LaunchColorCop()
    {
        var exe = Environment.GetEnvironmentVariable("COLORCOP_EXE");

        if (string.IsNullOrWhiteSpace(exe))
        {
            var directory = new DirectoryInfo(AppContext.BaseDirectory);

            while (directory != null &&
                   !File.Exists(Path.Combine(directory.FullName, "ColorCop.slnx")))
            {
                directory = directory.Parent;
            }

            if (directory == null)
                Assert.Fail("Could not locate ColorCop.slnx.");

            exe = Path.Combine(directory!.FullName, "ColorCop", "Debug", "ColorCop.exe");
        }

        if (!File.Exists(exe))
            Assert.Fail($"ColorCop.exe not found: {exe}");

        application = Application.Launch(exe!);
        automation = new UIA3Automation();
        Window = application.GetMainWindow(automation) ?? throw new InvalidOperationException("ColorCop main window not found.");
    }

    [TearDown]
    public void CloseColorCop()
    {
        try { application?.Close(); }
        finally
        {
            automation?.Dispose();
            application?.Dispose();
        }
    }
}
