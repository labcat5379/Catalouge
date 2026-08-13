#ifndef SETTINGS_H
#define SETTINGS_H

struct Settings
{
    bool allowChangeDD = true;
    int itemIconSizeH = 30;
    int itemIconSizeV = 30;
    int itemIconAspectRatio = 1;
    // Qt::IgnoreAspectRatio = 0
    // Qt::KeepAspectRatio = 1
    // Qt::KeepAspectRatioByExpanding = 2
};

#endif // SETTINGS_H
