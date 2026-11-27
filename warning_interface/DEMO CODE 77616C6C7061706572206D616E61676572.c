#include <stdio.h>      // Provides printf(), which displays output.
#include <windows.h>    // Provides Windows API functions, including SystemParametersInfoA().


int main(void)
{
    // Stores the full path of the image that will be used as wallpaper.
    const char *wallpaperPath = "C:\\Users\\User\\Pictures\\wallpaper.jpg";

    // Changes the desktop wallpaper using the Windows API.
    if (SystemParametersInfoA(
        SPI_SETDESKWALLPAPER,             // Specifies the wallpaper-changing operation.
        0,                                // Unused parameter for this operation.
        (PVOID)wallpaperPath,             // Pointer to the image file path.
        SPIF_UPDATEINIFILE | SPIF_SENDCHANGE // Saves the setting and broadcasts the change.
    ))
    {
        printf("Wallpaper changed successfully!\n");
    }
    else
    {
        // Displays an error message if the operation fails.
        printf("Error: Failed to change wallpaper.\n");
    }

    return 0;
}