#pragma once

#include "stdafx.h"
#include "ImageProcessor.h"

class CAboutDlg : public CDialogEx
{
public:
    CAboutDlg();

    enum { IDD = IDD_ABOUTBOX };

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

protected:
    DECLARE_MESSAGE_MAP()
};

class CImageEdgeDetectionDlg : public CDialogEx
{
public:
    CImageEdgeDetectionDlg(CWnd* pParent = NULL);

    enum { IDD = IDD_IMAGE_EDGE_DETECTION_DIALOG };

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

protected:
    HICON m_hIcon;

    virtual BOOL OnInitDialog();
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    DECLARE_MESSAGE_MAP()

public:
    afx_msg void OnBnClickedButtonLoad();
    afx_msg void OnBnClickedButtonProcess();
    afx_msg void OnBnClickedButtonSave();
    afx_msg void OnBnClickedButtonReset();
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnBnClickedCheckShowGradient();
    afx_msg void OnBnClickedCheckShowNms();

private:
    void InitSliders();
    void UpdateSliderValues();
    void UpdateDisplay();
    void DrawBitmap(CDC* pDC, CRect rect, Bitmap* pBitmap);
    void ProcessAndUpdate();

    CImageProcessor m_ImageProcessor;

    CSliderCtrl m_sliderGaussian;
    CSliderCtrl m_sliderHighThreshold;
    CSliderCtrl m_sliderLowThreshold;

    CStatic m_staticOriginal;
    CStatic m_staticResult;
    CStatic m_staticGradient;
    CStatic m_staticAfterNMS;

    CStatic m_staticGaussianValue;
    CStatic m_staticHighValue;
    CStatic m_staticLowValue;
    CStatic m_staticInfo;

    CButton m_checkShowGradient;
    CButton m_checkShowNMS;

    BOOL m_bShowGradient;
    BOOL m_bShowNMS;

    double m_dGaussianSigma;
    double m_dHighThreshold;
    double m_dLowThreshold;

    CString m_strImagePath;
    BOOL m_bImageLoaded;
};
