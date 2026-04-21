#include "stdafx.h"
#include "ImageProcessor.h"

CImageProcessor::CImageProcessor(void)
    : m_pOriginalBitmap(NULL)
    , m_pGaussianBitmap(NULL)
    , m_pGradientBitmap(NULL)
    , m_pNMSBitmap(NULL)
    , m_pResultBitmap(NULL)
    , m_dGaussianSigma(1.0)
    , m_dHighThreshold(50.0)
    , m_dLowThreshold(20.0)
    , m_nWidth(0)
    , m_nHeight(0)
{
}

CImageProcessor::~CImageProcessor(void)
{
    Reset();
}

void CImageProcessor::Reset()
{
    if (m_pOriginalBitmap)
    {
        delete m_pOriginalBitmap;
        m_pOriginalBitmap = NULL;
    }
    if (m_pGaussianBitmap)
    {
        delete m_pGaussianBitmap;
        m_pGaussianBitmap = NULL;
    }
    if (m_pGradientBitmap)
    {
        delete m_pGradientBitmap;
        m_pGradientBitmap = NULL;
    }
    if (m_pNMSBitmap)
    {
        delete m_pNMSBitmap;
        m_pNMSBitmap = NULL;
    }
    if (m_pResultBitmap)
    {
        delete m_pResultBitmap;
        m_pResultBitmap = NULL;
    }

    m_grayImage.clear();
    m_gradientX.clear();
    m_gradientY.clear();
    m_gradientMagnitude.clear();
    m_gradientDirection.clear();
    m_nmsImage.clear();
    m_edgeImage.clear();
    m_nWidth = 0;
    m_nHeight = 0;
}

BOOL CImageProcessor::LoadImage(LPCTSTR lpszPath)
{
    Reset();

    m_pOriginalBitmap = Bitmap::FromFile(lpszPath);
    if (!m_pOriginalBitmap || m_pOriginalBitmap->GetLastStatus() != Ok)
    {
        if (m_pOriginalBitmap)
        {
            delete m_pOriginalBitmap;
            m_pOriginalBitmap = NULL;
        }
        return FALSE;
    }

    m_nWidth = m_pOriginalBitmap->GetWidth();
    m_nHeight = m_pOriginalBitmap->GetHeight();

    BitmapToGrayMatrix(m_pOriginalBitmap, m_grayImage, m_nWidth, m_nHeight);

    return TRUE;
}

BOOL CImageProcessor::SaveImage(LPCTSTR lpszPath)
{
    if (!m_pResultBitmap)
        return FALSE;

    CLSID clsid;
    CString strPath = lpszPath;
    CString ext = strPath.Right(4);
    ext.MakeLower();

    if (ext == _T(".bmp"))
        GetEncoderClsid(L"image/bmp", &clsid);
    else if (ext == _T(".jpg") || ext == _T("jpeg"))
        GetEncoderClsid(L"image/jpeg", &clsid);
    else if (ext == _T(".png"))
        GetEncoderClsid(L"image/png", &clsid);
    else
        GetEncoderClsid(L"image/bmp", &clsid);

    Status status = m_pResultBitmap->Save(lpszPath, &clsid, NULL);
    return (status == Ok);
}

void CImageProcessor::Process()
{
    if (m_grayImage.empty())
        return;

    GaussianBlur(m_dGaussianSigma);
    SobelGradient();
    NonMaximumSuppression();
    DoubleThreshold(m_dHighThreshold, m_dLowThreshold);
    EdgeLinking();
}

void CImageProcessor::CreateGaussianKernel(std::vector<std::vector<double>>& kernel, int& size, double sigma)
{
    size = (int)(6 * sigma + 1);
    if (size % 2 == 0)
        size++;

    int halfSize = size / 2;
    kernel.resize(size, std::vector<double>(size, 0.0));

    double sum = 0.0;
    double sigma2 = 2 * sigma * sigma;
    double sigma2Pi = sigma2 * 3.1415926535;

    for (int x = -halfSize; x <= halfSize; x++)
    {
        for (int y = -halfSize; y <= halfSize; y++)
        {
            double exponent = -(x * x + y * y) / sigma2;
            kernel[x + halfSize][y + halfSize] = exp(exponent) / sigma2Pi;
            sum += kernel[x + halfSize][y + halfSize];
        }
    }

    for (int x = 0; x < size; x++)
    {
        for (int y = 0; y < size; y++)
        {
            kernel[x][y] /= sum;
        }
    }
}

BYTE CImageProcessor::Clamp(int value)
{
    if (value < 0) return 0;
    if (value > 255) return 255;
    return (BYTE)value;
}

BYTE CImageProcessor::ClampDouble(double value)
{
    if (value < 0.0) return 0;
    if (value > 255.0) return 255;
    return (BYTE)value;
}

void CImageProcessor::Convolve(const std::vector<std::vector<BYTE>>& src, std::vector<std::vector<double>>& dst,
                                int width, int height, const std::vector<std::vector<double>>& kernel, int kernelSize)
{
    dst.resize(height, std::vector<double>(width, 0.0));
    int halfSize = kernelSize / 2;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            double sum = 0.0;
            for (int ky = 0; ky < kernelSize; ky++)
            {
                for (int kx = 0; kx < kernelSize; kx++)
                {
                    int srcX = x - halfSize + kx;
                    int srcY = y - halfSize + ky;

                    if (srcX >= 0 && srcX < width && srcY >= 0 && srcY < height)
                    {
                        sum += (double)src[srcY][srcX] * kernel[ky][kx];
                    }
                }
            }
            dst[y][x] = sum;
        }
    }
}

void CImageProcessor::ConvolveSobel(const std::vector<std::vector<BYTE>>& src,
                                     std::vector<std::vector<double>>& gradientX,
                                     std::vector<std::vector<double>>& gradientY,
                                     int width, int height)
{
    std::vector<std::vector<int>> sobelX = {
        {-1, 0, 1},
        {-2, 0, 2},
        {-1, 0, 1}
    };

    std::vector<std::vector<int>> sobelY = {
        {-1, -2, -1},
        {0, 0, 0},
        {1, 2, 1}
    };

    gradientX.resize(height, std::vector<double>(width, 0.0));
    gradientY.resize(height, std::vector<double>(width, 0.0));

    for (int y = 1; y < height - 1; y++)
    {
        for (int x = 1; x < width - 1; x++)
        {
            double gx = 0.0, gy = 0.0;
            for (int ky = 0; ky < 3; ky++)
            {
                for (int kx = 0; kx < 3; kx++)
                {
                    int srcX = x - 1 + kx;
                    int srcY = y - 1 + ky;
                    gx += (double)src[srcY][srcX] * sobelY[ky][kx];
                    gy += (double)src[srcY][srcX] * sobelX[ky][kx];
                }
            }
            gradientX[y][x] = gx;
            gradientY[y][x] = gy;
        }
    }
}

void CImageProcessor::BitmapToGrayMatrix(Bitmap* pBitmap, std::vector<std::vector<BYTE>>& matrix, int& width, int& height)
{
    width = pBitmap->GetWidth();
    height = pBitmap->GetHeight();
    matrix.resize(height, std::vector<BYTE>(width, 0));

    BitmapData bitmapData;
    Rect rect(0, 0, width, height);
    pBitmap->LockBits(&rect, ImageLockModeRead, PixelFormat32bppARGB, &bitmapData);

    BYTE* pPixels = (BYTE*)bitmapData.Scan0;
    int stride = bitmapData.Stride;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int index = y * stride + x * 4;
            BYTE blue = pPixels[index];
            BYTE green = pPixels[index + 1];
            BYTE red = pPixels[index + 2];
            matrix[y][x] = (BYTE)((red * 0.299 + green * 0.587 + blue * 0.114) + 0.5);
        }
    }

    pBitmap->UnlockBits(&bitmapData);
}

void CImageProcessor::GrayMatrixToBitmap(const std::vector<std::vector<BYTE>>& matrix, int width, int height, Bitmap*& pBitmap)
{
    if (pBitmap)
        delete pBitmap;

    pBitmap = new Bitmap(width, height, PixelFormat32bppARGB);
    BitmapData bitmapData;
    Rect rect(0, 0, width, height);
    pBitmap->LockBits(&rect, ImageLockModeWrite, PixelFormat32bppARGB, &bitmapData);

    BYTE* pPixels = (BYTE*)bitmapData.Scan0;
    int stride = bitmapData.Stride;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int index = y * stride + x * 4;
            BYTE value = matrix[y][x];
            pPixels[index] = value;
            pPixels[index + 1] = value;
            pPixels[index + 2] = value;
            pPixels[index + 3] = 255;
        }
    }

    pBitmap->UnlockBits(&bitmapData);
}

void CImageProcessor::GradientToBitmap(const std::vector<std::vector<double>>& magnitude, int width, int height, Bitmap*& pBitmap)
{
    std::vector<std::vector<BYTE>> normalized;
    NormalizeMatrix(magnitude, normalized, width, height);
    GrayMatrixToBitmap(normalized, width, height, pBitmap);
}

void CImageProcessor::NormalizeMatrix(const std::vector<std::vector<double>>& src, std::vector<std::vector<BYTE>>& dst, int width, int height)
{
    dst.resize(height, std::vector<BYTE>(width, 0));

    double maxVal = 0.0;
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (src[y][x] > maxVal)
                maxVal = src[y][x];
        }
    }

    if (maxVal > 0.0)
    {
        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                dst[y][x] = ClampDouble((src[y][x] / maxVal) * 255.0);
            }
        }
    }
}

void CImageProcessor::GaussianBlur(double sigma)
{
    if (m_grayImage.empty())
        return;

    std::vector<std::vector<double>> kernel;
    int kernelSize;
    CreateGaussianKernel(kernel, kernelSize, sigma);

    std::vector<std::vector<double>> blurred;
    Convolve(m_grayImage, blurred, m_nWidth, m_nHeight, kernel, kernelSize);

    std::vector<std::vector<BYTE>> blurredByte(m_nHeight, std::vector<BYTE>(m_nWidth, 0));
    for (int y = 0; y < m_nHeight; y++)
    {
        for (int x = 0; x < m_nWidth; x++)
        {
            blurredByte[y][x] = ClampDouble(blurred[y][x]);
        }
    }

    m_grayImage = blurredByte;
    GrayMatrixToBitmap(blurredByte, m_nWidth, m_nHeight, m_pGaussianBitmap);
}

void CImageProcessor::SobelGradient()
{
    if (m_grayImage.empty())
        return;

    ConvolveSobel(m_grayImage, m_gradientX, m_gradientY, m_nWidth, m_nHeight);

    m_gradientMagnitude.resize(m_nHeight, std::vector<double>(m_nWidth, 0.0));
    m_gradientDirection.resize(m_nHeight, std::vector<double>(m_nWidth, 0.0));

    for (int y = 0; y < m_nHeight; y++)
    {
        for (int x = 0; x < m_nWidth; x++)
        {
            double gx = m_gradientX[y][x];
            double gy = m_gradientY[y][x];
            m_gradientMagnitude[y][x] = sqrt(gx * gx + gy * gy);
            m_gradientDirection[y][x] = atan2(gy, gx) * 180.0 / 3.1415926535;

            if (m_gradientDirection[y][x] < 0)
                m_gradientDirection[y][x] += 180.0;
        }
    }

    GradientToBitmap(m_gradientMagnitude, m_nWidth, m_nHeight, m_pGradientBitmap);
}

void CImageProcessor::NonMaximumSuppression()
{
    if (m_gradientMagnitude.empty())
        return;

    m_nmsImage.resize(m_nHeight, std::vector<BYTE>(m_nWidth, 0));

    for (int y = 1; y < m_nHeight - 1; y++)
    {
        for (int x = 1; x < m_nWidth - 1; x++)
        {
            double angle = m_gradientDirection[y][x];
            double mag = m_gradientMagnitude[y][x];

            double neighbor1 = 0.0, neighbor2 = 0.0;

            if ((angle >= 0 && angle < 22.5) || (angle >= 157.5 && angle <= 180))
            {
                neighbor1 = m_gradientMagnitude[y][x - 1];
                neighbor2 = m_gradientMagnitude[y][x + 1];
            }
            else if (angle >= 22.5 && angle < 67.5)
            {
                neighbor1 = m_gradientMagnitude[y - 1][x + 1];
                neighbor2 = m_gradientMagnitude[y + 1][x - 1];
            }
            else if (angle >= 67.5 && angle < 112.5)
            {
                neighbor1 = m_gradientMagnitude[y - 1][x];
                neighbor2 = m_gradientMagnitude[y + 1][x];
            }
            else if (angle >= 112.5 && angle < 157.5)
            {
                neighbor1 = m_gradientMagnitude[y - 1][x - 1];
                neighbor2 = m_gradientMagnitude[y + 1][x + 1];
            }

            if (mag >= neighbor1 && mag >= neighbor2)
                m_nmsImage[y][x] = ClampDouble(mag);
            else
                m_nmsImage[y][x] = 0;
        }
    }

    std::vector<std::vector<double>> nmsDouble(m_nHeight, std::vector<double>(m_nWidth, 0.0));
    for (int y = 0; y < m_nHeight; y++)
    {
        for (int x = 0; x < m_nWidth; x++)
        {
            nmsDouble[y][x] = m_nmsImage[y][x];
        }
    }
    GradientToBitmap(nmsDouble, m_nWidth, m_nHeight, m_pNMSBitmap);
}

void CImageProcessor::DoubleThreshold(double highThreshold, double lowThreshold)
{
    if (m_nmsImage.empty())
        return;

    m_edgeImage.resize(m_nHeight, std::vector<BYTE>(m_nWidth, 0));

    double scaledHigh = highThreshold * 2.55;
    double scaledLow = lowThreshold * 2.55;

    for (int y = 0; y < m_nHeight; y++)
    {
        for (int x = 0; x < m_nWidth; x++)
        {
            if (m_nmsImage[y][x] >= scaledHigh)
                m_edgeImage[y][x] = 255;
            else if (m_nmsImage[y][x] >= scaledLow)
                m_edgeImage[y][x] = 128;
            else
                m_edgeImage[y][x] = 0;
        }
    }
}

void CImageProcessor::EdgeLinking()
{
    if (m_edgeImage.empty())
        return;

    std::vector<std::vector<bool>> visited(m_nHeight, std::vector<bool>(m_nWidth, false));

    for (int y = 1; y < m_nHeight - 1; y++)
    {
        for (int x = 1; x < m_nWidth - 1; x++)
        {
            if (m_edgeImage[y][x] == 255 && !visited[y][x])
            {
                std::vector<std::pair<int, int>> stack;
                stack.push_back(std::make_pair(x, y));
                visited[y][x] = true;

                while (!stack.empty())
                {
                    std::pair<int, int> current = stack.back();
                    stack.pop_back();
                    int cx = current.first;
                    int cy = current.second;

                    for (int dy = -1; dy <= 1; dy++)
                    {
                        for (int dx = -1; dx <= 1; dx++)
                        {
                            if (dx == 0 && dy == 0) continue;

                            int nx = cx + dx;
                            int ny = cy + dy;

                            if (nx >= 0 && nx < m_nWidth && ny >= 0 && ny < m_nHeight && !visited[ny][nx])
                            {
                                if (m_edgeImage[ny][nx] == 128 || m_edgeImage[ny][nx] == 255)
                                {
                                    m_edgeImage[ny][nx] = 255;
                                    visited[ny][nx] = true;
                                    stack.push_back(std::make_pair(nx, ny));
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    for (int y = 0; y < m_nHeight; y++)
    {
        for (int x = 0; x < m_nWidth; x++)
        {
            if (m_edgeImage[y][x] == 128)
                m_edgeImage[y][x] = 0;
        }
    }

    GrayMatrixToBitmap(m_edgeImage, m_nWidth, m_nHeight, m_pResultBitmap);
}

int GetEncoderClsid(const WCHAR* format, CLSID* pClsid)
{
    UINT num = 0;
    UINT size = 0;

    GetImageEncodersSize(&num, &size);
    if (size == 0)
        return -1;

    ImageCodecInfo* pImageCodecInfo = (ImageCodecInfo*)(malloc(size));
    if (pImageCodecInfo == NULL)
        return -1;

    GetImageEncoders(num, size, pImageCodecInfo);

    for (UINT j = 0; j < num; ++j)
    {
        if (wcscmp(pImageCodecInfo[j].MimeType, format) == 0)
        {
            *pClsid = pImageCodecInfo[j].Clsid;
            free(pImageCodecInfo);
            return j;
        }
    }

    free(pImageCodecInfo);
    return -1;
}
