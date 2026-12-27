#include "hassium.h"

HSLCOLOR
RGBToHSL(
    RGBQUAD rgb
)
{
    HSLCOLOR hsl;

    BYTE r = rgb.rgbRed;
    BYTE g = rgb.rgbGreen;
    BYTE b = rgb.rgbBlue;

    FLOAT _r = (FLOAT)r / 255.f;
    FLOAT _g = (FLOAT)g / 255.f;
    FLOAT _b = (FLOAT)b / 255.f;

    FLOAT rgbMin = min(min(_r, _g), _b);
    FLOAT rgbMax = max(max(_r, _g), _b);

    FLOAT fDelta = rgbMax - rgbMin;
    FLOAT deltaR;
    FLOAT deltaG;
    FLOAT deltaB;

    FLOAT h = 0.f;
    FLOAT s = 0.f;
    FLOAT l = (FLOAT)((rgbMax + rgbMin) / 2.f);

    if (fDelta != 0.f)
    {
        s = l < .5f ? (FLOAT)(fDelta / (rgbMax + rgbMin)) : (FLOAT)(fDelta / (2.f - rgbMax - rgbMin));
        deltaR = (FLOAT)(((rgbMax - _r) / 6.f + (fDelta / 2.f)) / fDelta);
        deltaG = (FLOAT)(((rgbMax - _g) / 6.f + (fDelta / 2.f)) / fDelta);
        deltaB = (FLOAT)(((rgbMax - _b) / 6.f + (fDelta / 2.f)) / fDelta);

        if (_r == rgbMax)
        {
            h = deltaB - deltaG;
        }
        else if (_g == rgbMax)
        {
            h = (1.f / 3.f) + deltaR - deltaB;
        }
        else if (_b == rgbMax)
        {
            h = (2.f / 3.f) + deltaG - deltaR;
        }

        if (h < 0.f)
        {
            h += 1.f;
        }
        if (h > 1.f)
        {
            h -= 1.f;
        }
    }

    hsl.h = h;
    hsl.s = s;
    hsl.l = l;
    return hsl;
}

RGBQUAD 
HSLToRGB(
    HSLCOLOR hsl
) {
    DOUBLE v;
    DOUBLE r, g, b;

    r = hsl.l;
    g = hsl.l;
    b = hsl.l;
    v = (hsl.l <= 0.5) ? (hsl.l * (1.0 + hsl.s)) : (hsl.l + hsl.s - hsl.l * hsl.s);
    if (v > 0)
    {
        DOUBLE m;
        DOUBLE sv;
        INT sextant;
        DOUBLE fract, vsf, mid1, mid2;

        m = hsl.l + hsl.l - v;
        sv = (v - m) / v;
        hsl.h *= 6.0;
        sextant = (INT)hsl.h;
        fract = hsl.h - sextant;
        vsf = v * sv * fract;
        mid1 = m + vsf;
        mid2 = v - vsf;
        switch (sextant)
        {
        case 0:
            r = v;
            g = mid1;
            b = m;
            break;
        case 1:
            r = mid2;
            g = v;
            b = m;
            break;
        case 2:
            r = m;
            g = v;
            b = mid1;
            break;
        case 3:
            r = m;
            g = mid2;
            b = v;
            break;
        case 4:
            r = mid1;
            g = m;
            b = v;
            break;
        case 5:
            r = v;
            g = m;
            b = mid2;
            break;
        }
    }
    RGBQUAD rgb;
    rgb.rgbRed = (BYTE)(r * 255.0f);
    rgb.rgbGreen = (BYTE)(g * 255.0f);
    rgb.rgbBlue = (BYTE)(b * 255.0f);
    return rgb;
}