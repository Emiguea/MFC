#pragma once

#include "stdafx.h"

class CImageProcessor
{
public:
    CImageProcessor(void);
    ~CImageProcessor(void);

    BOOL LoadImage(LPCTSTR lpszPath);
    BOOL SaveImage(LPCTSTR lpszPath);
    void Process();

    // 高斯平滑
    void GaussianBlur(double sigma = 1.0);
    
    // Sobel梯度计算
    void SobelGradient();
    
    // 非极大值抑制
    void NonMaximumSuppression();
    
    // 双阈值检测
    void DoubleThreshold(double highThreshold = 50.0, double lowThreshold = 20.0);
    
    // 边缘连接
    void EdgeLinking();

    // 获取处理步骤的图像
    Bitmap* GetOriginalImage() const { return m_pOriginalBitmap; }
    Bitmap* GetGaussianImage() const { return m_pGaussianBitmap; }
    Bitmap* GetGradientImage() const { return m_pGradientBitmap; }
    Bitmap* GetNMSImage() const { return m_pNMSBitmap; }
    Bitmap* GetResultImage() const { return m_pResultBitmap; }

    // 设置参数
    void SetGaussianSigma(double sigma) { m_dGaussianSigma = sigma; }
    void SetHighThreshold(double threshold) { m_dHighThreshold = threshold; }
    void SetLowThreshold(double threshold) { m_dLowThreshold = threshold; }

    // 获取参数
    double GetGaussianSigma() const { return m_dGaussianSigma; }
    double GetHighThreshold() const { return m_dHighThreshold; }
    double GetLowThreshold() const { return m_dLowThreshold; }

    // 重置
    void Reset();

private:
    // 内部辅助函数
    void CreateGaussianKernel(std::vector<std::vector<double>>& kernel, int& size, double sigma);
    void Convolve(const std::vector<std::vector<BYTE>>& src, std::vector<std::vector<double>>& dst,
                   int width, int height, const std::vector<std::vector<double>>& kernel, int kernelSize);
    void ConvolveSobel(const std::vector<std::vector<BYTE>>& src, 
                        std::vector<std::vector<double>>& gradientX,
                        std::vector<std::vector<double>>& gradientY,
                        int width, int height);
    BYTE Clamp(int value);
    BYTE ClampDouble(double value);
    void BitmapToGrayMatrix(Bitmap* pBitmap, std::vector<std::vector<BYTE>>& matrix, int& width, int& height);
    void GrayMatrixToBitmap(const std::vector<std::vector<BYTE>>& matrix, int width, int height, Bitmap*& pBitmap);
    void GradientToBitmap(const std::vector<std::vector<double>>& magnitude, int width, int height, Bitmap*& pBitmap);
    void NormalizeMatrix(const std::vector<std::vector<double>>& src, std::vector<std::vector<BYTE>>& dst, int width, int height);

    // 成员变量
    Bitmap* m_pOriginalBitmap;
    Bitmap* m_pGaussianBitmap;
    Bitmap* m_pGradientBitmap;
    Bitmap* m_pNMSBitmap;
    Bitmap* m_pResultBitmap;

    // 参数
    double m_dGaussianSigma;
    double m_dHighThreshold;
    double m_dLowThreshold;

    // 中间数据
    std::vector<std::vector<BYTE>> m_grayImage;
    std::vector<std::vector<double>> m_gradientX;
    std::vector<std::vector<double>> m_gradientY;
    std::vector<std::vector<double>> m_gradientMagnitude;
    std::vector<std::vector<double>> m_gradientDirection;
    std::vector<std::vector<BYTE>> m_nmsImage;
    std::vector<std::vector<BYTE>> m_edgeImage;
    int m_nWidth;
    int m_nHeight;
};
