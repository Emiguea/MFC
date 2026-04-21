#include "stdafx.h"
#include "ImageEdgeDetection.h"
#include "ImageEdgeDetectionDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CImageEdgeDetectionDlg::CImageEdgeDetectionDlg(CWnd* pParent)
    : CDialogEx(CImageEdgeDetectionDlg::IDD, pParent)
    , m_dGaussianSigma(1.0)
    , m_dHighThreshold(50.0)
    , m_dLowThreshold(20.0)
    , m_bShowGradient(FALSE)
    , m_bShowNMS(FALSE)
    , m_bImageLoaded(FALSE)
{
    m_hIcon = ::LoadIcon(NULL, IDI_APPLICATION);
}

void CImageEdgeDetectionDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_SLIDER_GAUSSIAN_SIGMA, m_sliderGaussian);
    DDX_Control(pDX, IDC_SLIDER_HIGH_THRESHOLD, m_sliderHighThreshold);
    DDX_Control(pDX, IDC_SLIDER_LOW_THRESHOLD, m_sliderLowThreshold);
    DDX_Control(pDX, IDC_STATIC_ORIGINAL, m_staticOriginal);
    DDX_Control(pDX, IDC_STATIC_RESULT, m_staticResult);
    DDX_Control(pDX, IDC_STATIC_GRADIENT, m_staticGradient);
    DDX_Control(pDX, IDC_STATIC_AFTER_NMS, m_staticAfterNMS);
    DDX_Control(pDX, IDC_STATIC_GAUSSIAN_VALUE, m_staticGaussianValue);
    DDX_Control(pDX, IDC_STATIC_HIGH_VALUE, m_staticHighValue);
    DDX_Control(pDX, IDC_STATIC_LOW_VALUE, m_staticLowValue);
    DDX_Control(pDX, IDC_STATIC_INFO, m_staticInfo);
    DDX_Control(pDX, IDC_CHECK_SHOW_GRADIENT, m_checkShowGradient);
    DDX_Control(pDX, IDC_CHECK_SHOW_NMS, m_checkShowNMS);
    DDX_Check(pDX, IDC_CHECK_SHOW_GRADIENT, m_bShowGradient);
    DDX_Check(pDX, IDC_CHECK_SHOW_NMS, m_bShowNMS);
}

BEGIN_MESSAGE_MAP(CImageEdgeDetectionDlg, CDialogEx)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_BUTTON_LOAD, &CImageEdgeDetectionDlg::OnBnClickedButtonLoad)
    ON_BN_CLICKED(IDC_BUTTON_PROCESS, &CImageEdgeDetectionDlg::OnBnClickedButtonProcess)
    ON_BN_CLICKED(IDC_BUTTON_SAVE, &CImageEdgeDetectionDlg::OnBnClickedButtonSave)
    ON_BN_CLICKED(IDC_BUTTON_RESET, &CImageEdgeDetectionDlg::OnBnClickedButtonReset)
    ON_WM_HSCROLL()
    ON_BN_CLICKED(IDC_CHECK_SHOW_GRADIENT, &CImageEdgeDetectionDlg::OnBnClickedCheckShowGradient)
    ON_BN_CLICKED(IDC_CHECK_SHOW_NMS, &CImageEdgeDetectionDlg::OnBnClickedCheckShowNms)
END_MESSAGE_MAP()

BOOL CImageEdgeDetectionDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
    ASSERT(IDM_ABOUTBOX < 0xF000);

    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL)
    {
        BOOL bNameValid;
        CString strAboutMenu;
        bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
        ASSERT(bNameValid);
        if (!strAboutMenu.IsEmpty())
        {
            pSysMenu->AppendMenu(MF_SEPARATOR);
            pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
        }
    }

    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    InitSliders();
    UpdateSliderValues();

    m_ImageProcessor.SetGaussianSigma(m_dGaussianSigma);
    m_ImageProcessor.SetHighThreshold(m_dHighThreshold);
    m_ImageProcessor.SetLowThreshold(m_dLowThreshold);

    return TRUE;
}

void CImageEdgeDetectionDlg::InitSliders()
{
    m_sliderGaussian.SetRange(1, 50);
    m_sliderGaussian.SetPos((int)(m_dGaussianSigma * 10));

    m_sliderHighThreshold.SetRange(10, 100);
    m_sliderHighThreshold.SetPos((int)m_dHighThreshold);

    m_sliderLowThreshold.SetRange(5, 80);
    m_sliderLowThreshold.SetPos((int)m_dLowThreshold);
}

void CImageEdgeDetectionDlg::UpdateSliderValues()
{
    m_dGaussianSigma = m_sliderGaussian.GetPos() / 10.0;
    m_dHighThreshold = m_sliderHighThreshold.GetPos();
    m_dLowThreshold = m_sliderLowThreshold.GetPos();

    CString strValue;
    strValue.Format(_T("%.1f"), m_dGaussianSigma);
    m_staticGaussianValue.SetWindowText(strValue);

    strValue.Format(_T("%.0f"), m_dHighThreshold);
    m_staticHighValue.SetWindowText(strValue);

    strValue.Format(_T("%.0f"), m_dLowThreshold);
    m_staticLowValue.SetWindowText(strValue);

    m_ImageProcessor.SetGaussianSigma(m_dGaussianSigma);
    m_ImageProcessor.SetHighThreshold(m_dHighThreshold);
    m_ImageProcessor.SetLowThreshold(m_dLowThreshold);
}

void CImageEdgeDetectionDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX)
    {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    }
    else
    {
        CDialogEx::OnSysCommand(nID, lParam);
    }
}

void CImageEdgeDetectionDlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this);

        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialogEx::OnPaint();
        UpdateDisplay();
    }
}

HCURSOR CImageEdgeDetectionDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

void CImageEdgeDetectionDlg::OnBnClickedButtonLoad()
{
    CFileDialog dlg(TRUE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
        _T("图像文件(*.bmp;*.jpg;*.jpeg;*.png;*.gif)|*.bmp;*.jpg;*.jpeg;*.png;*.gif|所有文件(*.*)|*.*||"), this);

    if (dlg.DoModal() == IDOK)
    {
        m_strImagePath = dlg.GetPathName();

        if (m_ImageProcessor.LoadImage(m_strImagePath))
        {
            m_bImageLoaded = TRUE;
            CString strInfo;
            strInfo.Format(_T("已加载图像: %s"), (LPCTSTR)m_strImagePath);
            m_staticInfo.SetWindowText(strInfo);
            UpdateDisplay();
        }
        else
        {
            m_bImageLoaded = FALSE;
            m_staticInfo.SetWindowText(_T("加载图像失败！"));
            AfxMessageBox(_T("无法加载图像，请检查文件格式是否正确。"));
        }
    }
}

void CImageEdgeDetectionDlg::OnBnClickedButtonProcess()
{
    if (!m_bImageLoaded)
    {
        AfxMessageBox(_T("请先加载图像！"));
        return;
    }

    ProcessAndUpdate();
}

void CImageEdgeDetectionDlg::ProcessAndUpdate()
{
    m_staticInfo.SetWindowText(_T("正在处理中..."));
    UpdateWindow();

    if (m_strImagePath.IsEmpty())
        return;

    if (!m_ImageProcessor.LoadImage(m_strImagePath))
    {
        m_staticInfo.SetWindowText(_T("重新加载图像失败！"));
        return;
    }

    m_ImageProcessor.SetGaussianSigma(m_dGaussianSigma);
    m_ImageProcessor.SetHighThreshold(m_dHighThreshold);
    m_ImageProcessor.SetLowThreshold(m_dLowThreshold);

    m_ImageProcessor.Process();

    CString strInfo;
    strInfo.Format(_T("处理完成 - 高斯σ: %.1f, 高阈值: %.0f, 低阈值: %.0f"),
        m_dGaussianSigma, m_dHighThreshold, m_dLowThreshold);
    m_staticInfo.SetWindowText(strInfo);

    UpdateDisplay();
}

void CImageEdgeDetectionDlg::OnBnClickedButtonSave()
{
    if (!m_ImageProcessor.GetResultImage())
    {
        AfxMessageBox(_T("请先处理图像！"));
        return;
    }

    CFileDialog dlg(FALSE, _T("bmp"), NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
        _T("位图文件(*.bmp)|*.bmp|JPEG文件(*.jpg)|*.jpg|PNG文件(*.png)|*.png||"), this);

    if (dlg.DoModal() == IDOK)
    {
        CString strPath = dlg.GetPathName();
        if (m_ImageProcessor.SaveImage(strPath))
        {
            m_staticInfo.SetWindowText(_T("图像保存成功！"));
        }
        else
        {
            m_staticInfo.SetWindowText(_T("图像保存失败！"));
            AfxMessageBox(_T("保存图像失败！"));
        }
    }
}

void CImageEdgeDetectionDlg::OnBnClickedButtonReset()
{
    m_dGaussianSigma = 1.0;
    m_dHighThreshold = 50.0;
    m_dLowThreshold = 20.0;
    m_bShowGradient = FALSE;
    m_bShowNMS = FALSE;

    m_sliderGaussian.SetPos((int)(m_dGaussianSigma * 10));
    m_sliderHighThreshold.SetPos((int)m_dHighThreshold);
    m_sliderLowThreshold.SetPos((int)m_dLowThreshold);

    m_checkShowGradient.SetCheck(BST_UNCHECKED);
    m_checkShowNMS.SetCheck(BST_UNCHECKED);

    UpdateSliderValues();

    if (m_bImageLoaded)
    {
        m_ImageProcessor.LoadImage(m_strImagePath);
        UpdateDisplay();
    }

    m_staticInfo.SetWindowText(_T("参数已重置为默认值"));
}

void CImageEdgeDetectionDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    CSliderCtrl* pSlider = reinterpret_cast<CSliderCtrl*>(pScrollBar);
    if (pSlider)
    {
        UpdateSliderValues();

        if (m_bImageLoaded)
        {
            ProcessAndUpdate();
        }
    }

    CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CImageEdgeDetectionDlg::OnBnClickedCheckShowGradient()
{
    UpdateData(TRUE);
    UpdateDisplay();
}

void CImageEdgeDetectionDlg::OnBnClickedCheckShowNms()
{
    UpdateData(TRUE);
    UpdateDisplay();
}

void CImageEdgeDetectionDlg::DrawBitmap(CDC* pDC, CRect rect, Bitmap* pBitmap)
{
    if (!pBitmap || !pDC)
        return;

    Graphics graphics(pDC->GetSafeHdc());
    graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    graphics.SetSmoothingMode(SmoothingModeHighQuality);

    int imgWidth = pBitmap->GetWidth();
    int imgHeight = pBitmap->GetHeight();

    double scaleX = (double)rect.Width() / imgWidth;
    double scaleY = (double)rect.Height() / imgHeight;
    double scale = min(scaleX, scaleY);

    int drawWidth = (int)(imgWidth * scale);
    int drawHeight = (int)(imgHeight * scale);
    int x = rect.left + (rect.Width() - drawWidth) / 2;
    int y = rect.top + (rect.Height() - drawHeight) / 2;

    graphics.DrawImage(pBitmap, x, y, drawWidth, drawHeight);
}

void CImageEdgeDetectionDlg::UpdateDisplay()
{
    CRect rectOriginal, rectResult, rectGradient, rectNMS;
    m_staticOriginal.GetClientRect(&rectOriginal);
    m_staticResult.GetClientRect(&rectResult);
    m_staticGradient.GetClientRect(&rectGradient);
    m_staticAfterNMS.GetClientRect(&rectNMS);

    m_staticOriginal.ClientToScreen(&rectOriginal);
    m_staticResult.ClientToScreen(&rectResult);
    m_staticGradient.ClientToScreen(&rectGradient);
    m_staticAfterNMS.ClientToScreen(&rectNMS);

    ScreenToClient(&rectOriginal);
    ScreenToClient(&rectResult);
    ScreenToClient(&rectGradient);
    ScreenToClient(&rectNMS);

    CClientDC dc(this);

    CBrush brushWhite(RGB(255, 255, 255));
    dc.FillRect(&rectOriginal, &brushWhite);
    dc.FillRect(&rectResult, &brushWhite);
    dc.FillRect(&rectGradient, &brushWhite);
    dc.FillRect(&rectNMS, &brushWhite);

    if (m_ImageProcessor.GetOriginalImage())
    {
        DrawBitmap(&dc, rectOriginal, m_ImageProcessor.GetOriginalImage());
    }

    if (m_ImageProcessor.GetResultImage())
    {
        DrawBitmap(&dc, rectResult, m_ImageProcessor.GetResultImage());
    }

    if (m_bShowGradient && m_ImageProcessor.GetGradientImage())
    {
        DrawBitmap(&dc, rectGradient, m_ImageProcessor.GetGradientImage());
    }
    else
    {
        CBrush brushGray(RGB(240, 240, 240));
        dc.FillRect(&rectGradient, &brushGray);
        dc.SetBkColor(RGB(240, 240, 240));
        dc.SetTextColor(RGB(128, 128, 128));
        dc.DrawText(_T("梯度图像\n(勾选\"显示梯度图\"查看)"), &rectGradient, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    if (m_bShowNMS && m_ImageProcessor.GetNMSImage())
    {
        DrawBitmap(&dc, rectNMS, m_ImageProcessor.GetNMSImage());
    }
    else
    {
        CBrush brushGray(RGB(240, 240, 240));
        dc.FillRect(&rectNMS, &brushGray);
        dc.SetBkColor(RGB(240, 240, 240));
        dc.SetTextColor(RGB(128, 128, 128));
        dc.DrawText(_T("非极大值抑制后\n(勾选\"显示NMS图\"查看)"), &rectNMS, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
}
