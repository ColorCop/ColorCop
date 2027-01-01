using FlaUI.Core.AutomationElements;
using FlaUI.Core.Input;
using FlaUI.Core.WindowsAPI;
using NUnit.Framework;

namespace ColorCopUITests;

/// <summary>
/// Tests RGB editing through actual keyboard interaction.
///
/// These tests verify that ColorCop correctly handles MFC EN_CHANGE
/// notifications as users type, without unexpectedly modifying
/// other RGB components.
/// </summary>
[TestFixture]
public class RgbEditTests : ColorCopFixture
{
    // RGB edit control IDs from ColorCop's resource.h.
    private const string RedId = "1000";
    private const string GreenId = "1001";
    private const string BlueId = "1002";

    private TextBox FindEdit(string id)
    {
        var element = Window.FindFirstDescendant(
            cf => cf.ByAutomationId(id));

        Assert.That(element, Is.Not.Null,
            $"RGB edit with AutomationId '{id}' not found. " +
            "Inspect the UI with Inspect.exe.");

        return element!.AsTextBox();
    }

    /// <summary>
    /// Simulates a user selecting the existing value and typing
    /// a replacement one character at a time.
    /// </summary>
    private static void EnterValue(TextBox box, string value)
    {
        box.Focus();

        // Select the existing value using Ctrl+A.
        Keyboard.TypeSimultaneously(
            VirtualKeyShort.CONTROL,
            VirtualKeyShort.KEY_A);

        // Type each digit separately to exercise EN_CHANGE.
        foreach (var digit in value)
        {
            Keyboard.Type(digit.ToString());
        }
    }

    /// <summary>
    /// Verifies that sequential keyboard edits preserve RGB values.
    ///
    /// Simulates entering:
    ///   255, 255, 255 (white)
    ///   255, 15, 255
    ///   255, 15, 0
    ///
    /// Each edit triggers the same EN_CHANGE notifications that
    /// occur during normal keyboard interaction.
    /// </summary>
    [Test]
    public void SequentialRgbEditsPreserveValues()
    {
        var red = FindEdit(RedId);
        var green = FindEdit(GreenId);
        var blue = FindEdit(BlueId);

        // Enter white using the keyboard.
        EnterValue(red, "255");
        EnterValue(green, "255");
        EnterValue(blue, "255");

        Assert.Multiple(() =>
        {
            Assert.That(red.Text, Is.EqualTo("255"));
            Assert.That(green.Text, Is.EqualTo("255"));
            Assert.That(blue.Text, Is.EqualTo("255"));
        });

        // Change green from 255 to 15.
        EnterValue(green, "15");

        Assert.Multiple(() =>
        {
            Assert.That(red.Text, Is.EqualTo("255"));
            Assert.That(green.Text, Is.EqualTo("15"));
            Assert.That(blue.Text, Is.EqualTo("255"));
        });

        // Change blue from 255 to 0.
        EnterValue(blue, "0");

        Assert.Multiple(() =>
        {
            Assert.That(red.Text, Is.EqualTo("255"));
            Assert.That(green.Text, Is.EqualTo("15"));
            Assert.That(blue.Text, Is.EqualTo("0"));
        });
    }
}
