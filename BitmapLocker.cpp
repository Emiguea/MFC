#include "stdafx.h"
#include "BitmapLocker.h"

CBitmapLocker::CBitmapLocker(Bitmap* pBitmap, const Rect& rect, ImageLockMode lockMode, PixelFormat pixelFormat)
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

CBitmapLocker::~CBitmapLocker()
{
    Unlock();
}

void CBitmapLocker::Unlock()
{
    if (m_bLocked && m_pBitmap)
    {
        m_pBitmap->UnlockBits(&m_bitmapData);
        m_bLocked = false;
    }
}

BitmapData* CBitmapLocker::GetBitmapData()
{
    return &m_bitmapData;
}

BYTE* CBitmapLocker::GetScan0()
{
    return (BYTE*)m_bitmapData.Scan0;
}

int CBitmapLocker::GetStride()
{
    return m_bitmapData.Stride;
}

bool CBitmapLocker::IsLocked() const
{
    return m_bLocked;
}
