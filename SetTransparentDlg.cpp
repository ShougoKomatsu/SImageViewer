// SetTransparentDlg.cpp : 実装ファイル
//

#include "stdafx.h"
#include "SImageViewer.h"
#include "SetTransparentDlg.h"
#include "afxdialogex.h"


// CSetTransparentDlg ダイアログ

IMPLEMENT_DYNAMIC(CSetTransparentDlg, CDialogEx)

CSetTransparentDlg::CSetTransparentDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CSetTransparentDlg::IDD, pParent)
{
	
//m_bByImage = false;
}

CSetTransparentDlg::~CSetTransparentDlg()
{
}

void CSetTransparentDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SET_TRANSPARENT_STATIC_BEFORE, m_pictureBefore);
	DDX_Control(pDX, IDC_SET_TRANSPARENT_STATIC_AFTER, m_pictureAfter);
	DDX_Control(pDX, IDC_SET_TRANSPARENT_STATIC_COLOR1, m_pictureColor1);
	DDX_Control(pDX, IDC_SET_TRANSPARENT_STATIC_COLOR2, m_pictureColor2);

	DDX_Text(pDX, IDC_SET_TRANSPARENT_EDIT_ALPHA, m_sEditUniAlpha);
	DDX_Text(pDX, IDC_SET_TRANSPARENT_EDIT_H_MIN, m_sEdit_H_Min);
	DDX_Text(pDX, IDC_SET_TRANSPARENT_EDIT_H_MAX, m_sEdit_H_Max);
	DDX_Text(pDX, IDC_SET_TRANSPARENT_EDIT_S_MIN, m_sEdit_S_Min);
	DDX_Text(pDX, IDC_SET_TRANSPARENT_EDIT_S_MAX, m_sEdit_S_Max);
	DDX_Text(pDX, IDC_SET_TRANSPARENT_EDIT_V_MIN, m_sEdit_V_Min);
	DDX_Text(pDX, IDC_SET_TRANSPARENT_EDIT_V_MAX, m_sEdit_V_Max);

    DDX_Control(pDX, IDC_SET_TRANSPARENT_EDIT_ALPHA, m_editUniAlpha);
	DDX_Control(pDX, IDC_SET_TRANSPARENT_EDIT_H_MIN, m_edit_H_Min);
    DDX_Control(pDX, IDC_SET_TRANSPARENT_EDIT_H_MAX, m_edit_H_Max);
	DDX_Control(pDX, IDC_SET_TRANSPARENT_EDIT_S_MIN, m_edit_S_Min);
    DDX_Control(pDX, IDC_SET_TRANSPARENT_EDIT_S_MAX, m_edit_S_Max);
	DDX_Control(pDX, IDC_SET_TRANSPARENT_EDIT_V_MIN, m_edit_V_Min);
    DDX_Control(pDX, IDC_SET_TRANSPARENT_EDIT_V_MAX, m_edit_V_Max);
}


BEGIN_MESSAGE_MAP(CSetTransparentDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CSetTransparentDlg::OnBnClickedOk)
	ON_EN_CHANGE(IDC_SET_TRANSPARENT_EDIT_ALPHA, &CSetTransparentDlg::OnChangeSetTransparentEditAlpha)
//	ON_EN_CHANGE(IDC_SET_TRANSPARENT_EDIT_H_MAX, &CSetTransparentDlg::OnChangeSetTransparentEditHMax)
//	ON_EN_CHANGE(IDC_SET_TRANSPARENT_EDIT_H_MIN, &CSetTransparentDlg::OnChangeSetTransparentEditHMin)
//	ON_EN_CHANGE(IDC_SET_TRANSPARENT_EDIT_S_MAX, &CSetTransparentDlg::OnChangeSetTransparentEditSMax)
//	ON_EN_CHANGE(IDC_SET_TRANSPARENT_EDIT_S_MIN, &CSetTransparentDlg::OnChangeSetTransparentEditSMin)
//	ON_EN_CHANGE(IDC_SET_TRANSPARENT_EDIT_V_MAX, &CSetTransparentDlg::OnChangeSetTransparentEditVMax)
//	ON_EN_CHANGE(IDC_SET_TRANSPARENT_EDIT_V_MIN, &CSetTransparentDlg::OnChangeSetTransparentEditVMin)
ON_BN_CLICKED(IDC_SET_TRANSPARENT_BUTTON_SET_HSV, &CSetTransparentDlg::OnBnClickedSetTransparentButtonSetHsv)
ON_BN_CLICKED(IDC_SET_TRANSPARENT_BUTTON_ALL_COLOR, &CSetTransparentDlg::OnBnClickedSetTransparentButtonAllColor)
END_MESSAGE_MAP()


// CSetTransparentDlg メッセージ ハンドラー


BOOL CSetTransparentDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

//	((CButton*)GetDlgItem(IDC_SET_TRANSPARENT_RADIO_UNIALPHA))->SetCheck(TRUE);
	
	CopyImage_CImage(&m_image,&m_imageTransparent);

	m_pictureBefore.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_image, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureBefore.Refresh();
	
	m_pictureAfter.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_image, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
    m_pictureAfter.Refresh();

	GenHSImage(&m_imageColor1, 256, 256, 0, 360, 0, 1, 1);
	m_pictureColor1.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_imageColor1, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureColor1.Refresh();

	m_dH_Min = 110;
	m_dH_Max = 130;

	m_sEdit_H_Min.Format(_T("%.1f"), m_dH_Min);
	m_sEdit_H_Max.Format(_T("%.1f"), m_dH_Max);

	m_dS_Min = 0.5;
	m_dS_Max = 0.7;
	
	m_sEdit_S_Min.Format(_T("%.3f"), m_dS_Min);
	m_sEdit_S_Max.Format(_T("%.3f"), m_dS_Max);
	m_dV_Min = 0.7;
	m_dV_Max = 0.9;
	m_sEdit_V_Min.Format(_T("%.3f"), m_dV_Min);
	m_sEdit_V_Max.Format(_T("%.3f"), m_dV_Max);

	int iRMin = min(255, max(0, 256 - m_dS_Max * 256));
	int iRMax = min(255, max(0, 256 - m_dS_Min * 256));
	int iCMin = min(255, max(0, m_dH_Min/360.0 * 256));
	int iCMax = min(255, max(0, m_dH_Max/360.0 * 256));
	CRect rect;
	rect.SetRect(iCMin, iRMin, iCMax, iRMax);
	m_pictureColor1.view.SetRect_i(&rect);
	
	GenVSImage(&m_imageColor2, 256, 256, (m_dH_Min+m_dH_Max)/2, 1, 0, 0, 1);

	iCMin = min(255, max(0, 256 - m_dV_Max * 256));	
	iCMax = min(255, max(0, 256 - m_dV_Min * 256));
	iRMin = min(255, max(0, 256 - m_dS_Max * 256));
	iRMax = min(255, max(0, 256 - m_dS_Min * 256));

	rect.SetRect(iCMin, iRMin, iCMax, iRMax);
	m_pictureColor2.view.SetRect_i(&rect);

	m_pictureColor2.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_imageColor2, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureColor2.Refresh();
	m_sEditUniAlpha.Format(_T("255"));
			UpdateData(FALSE);

//	m_pictureColor1.m_bHBar2=true;
//	m_pictureColor1.m_iHBar2=100;
	
//	m_pictureColor1.m_bVBar1=true;
//	m_pictureColor1.m_iVBar1=10;
	
//	m_pictureColor1.m_bVBar2=true;
//	m_pictureColor1.m_iVBar2=100;

			this->SetForegroundWindow();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 例外 : OCX プロパティ ページは必ず FALSE を返します。
}


	void CSetTransparentDlg::SetValueByText(const double dH_min, const double dH_max, const double dS_min, const double dS_max, const double dV_min, const double dV_max)
{
//	if(m_bByImage == true){m_bByImage=false;  return;}

	m_dH_Min=dH_min;
	m_dH_Max=dH_max;
	m_dS_Min=dS_min;
	m_dS_Max=dS_max;
	m_dV_Min=dV_min;
	m_dV_Max=dV_max;

	GenVSImage(&m_imageColor2, 256, 256, (m_dH_Min+m_dH_Max)/2, 1, 0, 0, 1);
	m_pictureColor2.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_imageColor2, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureColor2.Refresh();

	int iRMin = min(255, max(0, 256 - m_dS_Max * 256));
	int iRMax = min(255, max(0, 256 - m_dS_Min * 256));
	int iCMin = min(255, max(0, m_dH_Min/360.0 * 256));
	int iCMax = min(255, max(0, m_dH_Max/360.0 * 256));
	CRect rect;
	rect.SetRect(iCMin, iRMin, iCMax, iRMax);
	m_pictureColor1.view.SetRect_i(&rect);
	m_pictureColor1.Refresh();

	iCMin = min(255, max(0, 256 - m_dV_Max * 256));	
	iCMax = min(255, max(0, 256 - m_dV_Min * 256));
	iRMin = min(255, max(0, 256 - m_dS_Max * 256));
	iRMax = min(255, max(0, 256 - m_dS_Min * 256));

	rect.SetRect(iCMin, iRMin, iCMax, iRMax);
	m_pictureColor2.view.SetRect_i(&rect);
	m_pictureColor2.Refresh();
	SetAlpha();
	}
void CSetTransparentDlg::SetValueByImg()
{
	CRect rect_i;
	rect_i = m_pictureColor1.view.GetRect_i();
	if(m_pictureColor1.GetModifiedRect(3)==true){m_dH_Min  = rect_i.left/256.0*360.0;}
	if(m_pictureColor1.GetModifiedRect(1)==true){m_dH_Max  = rect_i.right/256.0*360.0;}
	if(m_pictureColor1.GetModifiedRect(2)==true){m_dS_Min  = (256-rect_i.bottom)/256.0;}
	if(m_pictureColor1.GetModifiedRect(0)==true){m_dS_Max  = (256-rect_i.top)/256.0;}
	m_pictureColor1.ResetRectModified();

	rect_i = m_pictureColor2.view.GetRect_i();
	if(m_pictureColor2.GetModifiedRect(1)==true){m_dV_Min  = (256-rect_i.right)/256.0;}
	if(m_pictureColor2.GetModifiedRect(3)==true){m_dV_Max  = (256-rect_i.left)/256.0;}
	if(m_pictureColor2.GetModifiedRect(2)==true){m_dS_Min  = (256-rect_i.bottom)/256.0;}
	if(m_pictureColor2.GetModifiedRect(0)==true){m_dS_Max  = (256-rect_i.top)/256.0;}
	m_pictureColor2.ResetRectModified();

	GenVSImage(&m_imageColor2, 256, 256, (m_dH_Min+m_dH_Max)/2, 1, 0, 0, 1);
	m_pictureColor2.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_imageColor2, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureColor2.Refresh();

	int iRMin = min(255, max(0, 256 - m_dS_Max * 256));
	int iRMax = min(255, max(0, 256 - m_dS_Min * 256));
	int iCMin = min(255, max(0, m_dH_Min/360.0 * 256));
	int iCMax = min(255, max(0, m_dH_Max/360.0 * 256));
	CRect rect;
	rect.SetRect(iCMin, iRMin, iCMax, iRMax);
	m_pictureColor1.view.SetRect_i(&rect);
	m_pictureColor1.Refresh();

	iCMin = min(255, max(0, 256 - m_dV_Max * 256));	
	iCMax = min(255, max(0, 256 - m_dV_Min * 256));
	iRMin = min(255, max(0, 256 - m_dS_Max * 256));
	iRMax = min(255, max(0, 256 - m_dS_Min * 256));

	rect.SetRect(iCMin, iRMin, iCMax, iRMax);
	m_pictureColor2.view.SetRect_i(&rect);
	m_pictureColor2.Refresh();
	
	m_sEdit_H_Min.Format(_T("%.1f"), m_dH_Min);
	m_sEdit_H_Max.Format(_T("%.1f"), m_dH_Max);
	m_sEdit_S_Min.Format(_T("%.3f"), m_dS_Min);
	m_sEdit_S_Max.Format(_T("%.3f"), m_dS_Max);
	m_sEdit_V_Min.Format(_T("%.3f"), m_dV_Min);
	m_sEdit_V_Max.Format(_T("%.3f"), m_dV_Max);
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_H_MAX))->SetWindowTextW(LPCTSTR(m_sEdit_H_Max));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_H_MIN))->SetWindowTextW(LPCTSTR(m_sEdit_H_Min));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_S_MAX))->SetWindowTextW(LPCTSTR(m_sEdit_S_Max));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_S_MIN))->SetWindowTextW(LPCTSTR(m_sEdit_S_Min));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_V_MAX))->SetWindowTextW(LPCTSTR(m_sEdit_V_Max));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_V_MIN))->SetWindowTextW(LPCTSTR(m_sEdit_V_Min));
	
	m_edit_H_Min.SetFocus();
	m_edit_H_Max.SetFocus();
	m_edit_S_Min.SetFocus();
	m_edit_S_Max.SetFocus();
	m_edit_V_Min.SetFocus();
	m_edit_V_Max.SetFocus();
	
	SetAlpha();
	}

BOOL CSetTransparentDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: ここに特定なコードを追加するか、もしくは基本クラスを呼び出してください。
	if(pMsg->message == WM_LBUTTONUP)
	{
		CDialogEx::PreTranslateMessage(pMsg);

		CPoint pointLocal_v=pMsg->pt;
		CRect rect;
		m_pictureColor1.GetWindowRect(&rect);
		if((isInTheRange(pointLocal_v.x,rect.left,rect.right) == true) && (isInTheRange(pointLocal_v.y,rect.top,rect.bottom) == true))
		{
			SetValueByImg();
			return CDialogEx::PreTranslateMessage(pMsg);
		}
		m_pictureColor2.GetWindowRect(&rect);
		if((isInTheRange(pointLocal_v.x,rect.left,rect.right) == true) && (isInTheRange(pointLocal_v.y,rect.top,rect.bottom) == true))
		{
			SetValueByImg();
			return CDialogEx::PreTranslateMessage(pMsg);
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CSetTransparentDlg::OnBnClickedOk()
{
	UpdateData(TRUE);
//	if(((CButton*)GetDlgItem(IDC_SET_TRANSPARENT_RADIO_UNIALPHA))->GetCheck()==TRUE){m_iUniAlpha = _ttoi(m_sEditUniAlpha);}

	SetAlpha();
	CDialogEx::OnOK();
}

	void CSetTransparentDlg::SetAlpha()
	{
	UpdateData(TRUE);
	ImgRGB imgRGB;
	_ConvertImage(&m_image,&imgRGB);
	ImgRGB imgRGB32;
	imgRGB32.Set(imgRGB.iWidth, imgRGB.iHeight, CHANNEL_4_8RGBA);
	
	double dH, dS, dV;

	for(int r=0; r<imgRGB32.iHeight; r++)
	{
		for(int c=0; c<imgRGB32.iWidth; c++)
		{
			imgRGB32.byImgR[r*imgRGB32.iWidth+c]=imgRGB.byImgR[r*imgRGB32.iWidth+c];
			imgRGB32.byImgG[r*imgRGB32.iWidth+c]=imgRGB.byImgG[r*imgRGB32.iWidth+c];
			imgRGB32.byImgB[r*imgRGB32.iWidth+c]=imgRGB.byImgB[r*imgRGB32.iWidth+c];

			RGBtoHSV(imgRGB.byImgR[r*imgRGB32.iWidth+c], imgRGB.byImgG[r*imgRGB32.iWidth+c], imgRGB.byImgB[r*imgRGB32.iWidth+c], &dH, &dS, &dV);
			if(dH<m_dH_Min){imgRGB32.byImgA[r*imgRGB32.iWidth+c]=imgRGB.byImgA[r*imgRGB32.iWidth+c]; continue;}
			if(dH>m_dH_Max){imgRGB32.byImgA[r*imgRGB32.iWidth+c]=imgRGB.byImgA[r*imgRGB32.iWidth+c]; continue;}
			if(dS<m_dS_Min){imgRGB32.byImgA[r*imgRGB32.iWidth+c]=imgRGB.byImgA[r*imgRGB32.iWidth+c]; continue;}
			if(dS>m_dS_Max){imgRGB32.byImgA[r*imgRGB32.iWidth+c]=imgRGB.byImgA[r*imgRGB32.iWidth+c]; continue;}
			if(dV<m_dV_Min){imgRGB32.byImgA[r*imgRGB32.iWidth+c]=imgRGB.byImgA[r*imgRGB32.iWidth+c]; continue;}
			if(dV>m_dV_Max){imgRGB32.byImgA[r*imgRGB32.iWidth+c]=imgRGB.byImgA[r*imgRGB32.iWidth+c]; continue;}

			imgRGB32.byImgA[r*imgRGB32.iWidth+c]=_ttoi(m_sEditUniAlpha);
		}
	}
	ConvertImage(&imgRGB32,&m_imageTransparent);
	m_pictureAfter.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_imageTransparent, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureAfter.Refresh();
	}

void CSetTransparentDlg::OnChangeSetTransparentEditAlpha()
{
	SetAlpha();
}

/*

void CSetTransparentDlg::OnChangeSetTransparentEditHMax()
{
	UpdateData(TRUE);
	double dVal = _ttof((LPCTSTR)m_sEdit_H_Max);
	SetValueByText(m_dH_Min, dVal, m_dS_Min, m_dS_Max, m_dV_Min, m_dV_Max);
}


void CSetTransparentDlg::OnChangeSetTransparentEditHMin()
{
	UpdateData(TRUE);
	double dVal = _ttof((LPCTSTR)m_sEdit_H_Min);
	SetValueByText(dVal, m_dH_Max, m_dS_Min, m_dS_Max, m_dV_Min, m_dV_Max);
}


void CSetTransparentDlg::OnChangeSetTransparentEditSMax()
{
	UpdateData(TRUE);
	double dVal = _ttof((LPCTSTR)m_sEdit_S_Max);
	SetValueByText(m_dH_Min, m_dH_Max, m_dS_Min, dVal, m_dV_Min, m_dV_Max);
}


void CSetTransparentDlg::OnChangeSetTransparentEditSMin()
{
	UpdateData(TRUE);
	double dVal = _ttof((LPCTSTR)m_sEdit_S_Min);
	SetValueByText(m_dH_Min, m_dH_Max, dVal, m_dS_Max, m_dV_Min, m_dV_Max);
}


void CSetTransparentDlg::OnChangeSetTransparentEditVMax()
{
	UpdateData(TRUE);
	double dVal = _ttof((LPCTSTR)m_sEdit_V_Max);
	SetValueByText(m_dH_Min, m_dH_Max, m_dS_Min, m_dS_Max, m_dV_Min, dVal);
}


void CSetTransparentDlg::OnChangeSetTransparentEditVMin()
{
	UpdateData(TRUE);
	double dVal = _ttof((LPCTSTR)m_sEdit_V_Min);
	SetValueByText(m_dH_Min, m_dH_Max, m_dS_Min, m_dS_Max, dVal, m_dV_Max);
}
*/

void CSetTransparentDlg::OnBnClickedSetTransparentButtonSetHsv()
{
	UpdateData(TRUE);
	m_dH_Max = _ttof((LPCTSTR)m_sEdit_H_Max);
	m_dH_Min = _ttof((LPCTSTR)m_sEdit_H_Min);
	m_dS_Max = _ttof((LPCTSTR)m_sEdit_S_Max);
	m_dS_Min = _ttof((LPCTSTR)m_sEdit_S_Min);
	m_dV_Max = _ttof((LPCTSTR)m_sEdit_V_Max);
	m_dV_Min = _ttof((LPCTSTR)m_sEdit_V_Min);
	SetValueByText(m_dH_Min, m_dH_Max, m_dS_Min, m_dS_Max, m_dV_Min, m_dV_Max);

}


void CSetTransparentDlg::OnBnClickedSetTransparentButtonAllColor()
{
	m_dH_Max = 360;
	m_dH_Min = 0;
	m_dS_Max = 1;
	m_dS_Min = 0;
	m_dV_Max = 1;
	m_dV_Min = 0;
	m_sEdit_H_Min.Format(_T("%.1f"), m_dH_Min);
	m_sEdit_H_Max.Format(_T("%.1f"), m_dH_Max);
	m_sEdit_S_Min.Format(_T("%.3f"), m_dS_Min);
	m_sEdit_S_Max.Format(_T("%.3f"), m_dS_Max);
	m_sEdit_V_Min.Format(_T("%.3f"), m_dV_Min);
	m_sEdit_V_Max.Format(_T("%.3f"), m_dV_Max);
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_H_MAX))->SetWindowTextW(LPCTSTR(m_sEdit_H_Max));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_H_MIN))->SetWindowTextW(LPCTSTR(m_sEdit_H_Min));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_S_MAX))->SetWindowTextW(LPCTSTR(m_sEdit_S_Max));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_S_MIN))->SetWindowTextW(LPCTSTR(m_sEdit_S_Min));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_V_MAX))->SetWindowTextW(LPCTSTR(m_sEdit_V_Max));
	((CEdit*)GetDlgItem(IDC_SET_TRANSPARENT_EDIT_V_MIN))->SetWindowTextW(LPCTSTR(m_sEdit_V_Min));
	
	m_edit_H_Min.SetFocus();
	m_edit_H_Max.SetFocus();
	m_edit_S_Min.SetFocus();
	m_edit_S_Max.SetFocus();
	m_edit_V_Min.SetFocus();
	m_edit_V_Max.SetFocus();
	SetValueByText(m_dH_Min, m_dH_Max, m_dS_Min, m_dS_Max, m_dV_Min, m_dV_Max);
}
