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

    // 高斯平滑（固定参数）
    void GaussianBlur(double sigma = 1.0);
    
    // 自适应高斯平滑（根据局部噪声动态调整sigma）
    void AdaptiveGaussianBlur(double minSigma = 0.5, double maxSigma = 2.0, int noiseWindowSize = 7);
    
    // Sobel梯度计算
    void SobelGradient();
    
    // Scharr梯度计算（对45°边缘更敏感）
    void ScharrGradient();
    
    // 非极大值抑制（4方向）
    void NonMaximumSuppression();
    
    // 非极大值抑制（8方向，更细粒度的方向量化）
    void NonMaximumSuppression8Direction();
    
    // 非极大值抑制（连续角度插值，最精确的方向量化）
    void NonMaximumSuppressionInterpolated();
    
    // 双阈值检测
    void DoubleThreshold(double highThreshold = 50.0, double lowThreshold = 20.0);
    
    // 边缘连接
    void EdgeLinking();

    // 处理模式选择
    enum class EdgeDetectionMode
    {
        Original,           // 原始实现：固定高斯 + Sobel + 4方向NMS
        ScharrOnly,         // 仅替换为Scharr算子
        AdaptiveGaussian,   // 仅使用自适应高斯
        EightDirection,     // 仅使用8方向NMS
        InterpolatedNMS,    // 仅使用插值NMS
        Balanced,           // 平衡模式：自适应高斯 + Scharr + 8方向NMS
        BestQuality         // 最佳质量：自适应高斯 + Scharr + 插值NMS
    };
    
    // 设置处理模式
    void SetDetectionMode(EdgeDetectionMode mode) { m_eDetectionMode = mode; }
    
    // 获取处理模式
    EdgeDetectionMode GetDetectionMode() const { return m_eDetectionMode; }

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
    
    // 设置自适应高斯参数
    void SetAdaptiveGaussianParams(double minSigma, double maxSigma, int windowSize)
    {
        m_dMinSigma = minSigma;
        m_dMaxSigma = maxSigma;
        m_nNoiseWindowSize = windowSize;
    }

    // 获取参数
    double GetGaussianSigma() const { return m_dGaussianSigma; }
    double GetHighThreshold() const { return m_dHighThreshold; }
    double GetLowThreshold() const { return m_dLowThreshold; }
    double GetMinSigma() const { return m_dMinSigma; }
    double GetMaxSigma() const { return m_dMaxSigma; }
    int GetNoiseWindowSize() const { return m_nNoiseWindowSize; }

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
    void ConvolveScharr(const std::vector<std::vector<BYTE>>& src,
                         std::vector<std::vector<double>>& gradientX,
                         std::vector<std::vector<double>>& gradientY,
                         int width, int height);
    
    // 自适应高斯辅助函数
    double EstimateLocalNoise(const std::vector<std::vector<BYTE>>& src, int x, int y, int windowSize);
    double NoiseToSigma(double noiseLevel, double minSigma, double maxSigma);
    void AdaptiveGaussianConvolve(const std::vector<std::vector<BYTE>>& src, 
                                   std::vector<std::vector<double>>& dst,
                                   int width, int height,
                                   const std::vector<std::vector<double>>& sigmaMap,
                                   double minSigma, double maxSigma);
    
    // NMS辅助函数
    double BilinearInterpolate(const std::vector<std::vector<double>>& src, double x, double y, int width, int height);
    void GetGradientNeighbors(double angle, int& dx1, int& dy1, int& dx2, int& dy2);
    void GetGradientNeighbors8Direction(double angle, int& dx1, int& dy1, int& dx2, int& dy2);
    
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
    double m_dMinSigma;        // 自适应高斯最小sigma
    double m_dMaxSigma;        // 自适应高斯最大sigma
    int m_nNoiseWindowSize;    // 噪声估计窗口大小
    
    // 处理模式
    EdgeDetectionMode m_eDetectionMode;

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
