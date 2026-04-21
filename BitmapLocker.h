#pragma once

#include "stdafx.h"

class CBitmapLocker
{
public:
    CBitmapLocker(Bitmap* pBitmap, const Rect& rect, ImageLockMode lockMode, PixelFormat pixelFormat)
        : m_pBitmap(pBitmap)
        , m_bLocked(false)
    {
        if (m_pBitmap)
        {
            Status status = m_pBitmap->LockBits(&rect, lockMode, pixelFormat, &m_bitmapData);
            if (status == Ok)
            {
                m_bLocked = true;
            }
        }
    }

    ~CBitmapLocker()
    {
        Unlock();
    }

    void Unlock()
    {
        if (m_bLocked && m_pBitmap)
        {
            m_pBitmap->UnlockBits(&m_bitmapData);
            m_bLocked = false;
        }
    }

    BitmapData* GetBitmapData() { return &m_bitmapData; }
    BYTE* GetScan0() { return (BYTE*)m_bitmapData.Scan0; }
    int GetStride() { return m_bitmapData.Stride; }
    bool IsLocked() const { return m_bLocked; }

private:
    CBitmapLocker(const CBitmapLocker&);
    CBitmapLocker& operator=(const CBitmapLocker&);

    Bitmap* m_pBitmap;
    BitmapData m_bitmapData;
    bool m_bLocked;
};
