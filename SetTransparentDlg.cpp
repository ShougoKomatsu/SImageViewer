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
    DDX_Control(pDX, IDC_SET_TRANSPARENT_EDIT_ALPHA, m_editUniAlpha);
}


BEGIN_MESSAGE_MAP(CSetTransparentDlg, CDialogEx)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDOK, &CSetTransparentDlg::OnBnClickedOk)
	ON_EN_CHANGE(IDC_SET_TRANSPARENT_EDIT_ALPHA, &CSetTransparentDlg::OnChangeSetTransparentEditAlpha)
	ON_WM_SETCURSOR()
END_MESSAGE_MAP()


// CSetTransparentDlg メッセージ ハンドラー


BOOL CSetTransparentDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	((CButton*)GetDlgItem(IDC_SET_TRANSPARENT_RADIO_UNIALPHA))->SetCheck(TRUE);
	
	CopyImage_CImage(&m_image,&m_imageTransparent);

	m_pictureBefore.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_image, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureBefore.Refresh();
	
	m_pictureAfter.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_image, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
    m_pictureAfter.Refresh();

	GenHSImage(&m_imageColor1, 256, 256, 0, 360, 0, 1, 1);
	m_pictureColor1.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_imageColor1, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureColor1.Refresh();

	dH_Min = 110;
	dH_Max = 130;

	dS_Min = 0.5;
	dS_Max = 0.7;
	
	dV_Min = 0.7;
	dV_Max = 0.9;

	int iRMin = min(255, max(0, 256 - dS_Max * 256));
	int iRMax = min(255, max(0, 256 - dS_Min * 256));
	int iCMin = min(255, max(0, dH_Min/360.0 * 256));
	int iCMax = min(255, max(0, dH_Max/360.0 * 256));
	CRect rect;
	rect.SetRect(iCMin, iRMin, iCMax, iRMax);
	m_pictureColor1.view.SetRect_i(&rect);
	
	GenVSImage(&m_imageColor2, 256, 256, (dH_Min+dH_Max)/2, 1, 0, 0, 1);

	iCMin = min(255, max(0, 256 - dV_Max * 256));	
	iCMax = min(255, max(0, 256 - dV_Min * 256));
	iRMin = min(255, max(0, 256 - dS_Max * 256));
	iRMax = min(255, max(0, 256 - dS_Min * 256));

	rect.SetRect(iCMin, iRMin, iCMax, iRMax);
	m_pictureColor2.view.SetRect_i(&rect);

	m_pictureColor2.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_imageColor2, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureColor2.Refresh();

//	m_pictureColor1.m_bHBar2=true;
//	m_pictureColor1.m_iHBar2=100;
	
//	m_pictureColor1.m_bVBar1=true;
//	m_pictureColor1.m_iVBar1=10;
	
//	m_pictureColor1.m_bVBar2=true;
//	m_pictureColor1.m_iVBar2=100;

	return TRUE;  // return TRUE unless you set the focus to a control
	// 例外 : OCX プロパティ ページは必ず FALSE を返します。
}


BOOL CSetTransparentDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
		if(m_pictureColor1.view.OnSetCursor(pWnd, nHitTest, message)==TRUE)
		{
			return TRUE;
		}
		if(m_pictureColor2.view.OnSetCursor(pWnd, nHitTest, message)==TRUE)
		{
			return TRUE;
		}
		return CDialogEx::OnSetCursor(pWnd, nHitTest, message);
}

BOOL CSetTransparentDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: ここに特定なコードを追加するか、もしくは基本クラスを呼び出してください。

	return CDialogEx::PreTranslateMessage(pMsg);
}


void CSetTransparentDlg::OnMouseMove(UINT nFlags, CPoint point_v)
{
	CPoint pointLocal_v=point_v;
	ClientToScreen(&pointLocal_v);
	m_pictureColor1.ScreenToClient(&pointLocal_v);
	CRect rect;
	m_pictureColor1.GetClientRect(&rect);
	if((isInTheRange(pointLocal_v.x,rect.left,rect.right) == true) && (isInTheRange(pointLocal_v.y,rect.top,rect.bottom) == true))
	{
		m_pictureColor1.view.OnMouseMove(nFlags, pointLocal_v, &m_pictureColor1.m_image, &m_pictureColor1);
	m_pictureColor1.Refresh();
	CDialogEx::OnMouseMove(nFlags, point_v);
		return;
	}
	else
	{
		m_pictureColor1.view.SetMouseMode( CHANGE_OUT_OF_REGION);
	}
	pointLocal_v=point_v;
	ClientToScreen(&pointLocal_v);
	m_pictureColor2.ScreenToClient(&pointLocal_v);
	m_pictureColor2.GetClientRect(&rect);
	if((isInTheRange(pointLocal_v.x,rect.left,rect.right) == true) && (isInTheRange(pointLocal_v.y,rect.top,rect.bottom) == true))
	{
		m_pictureColor2.view.OnMouseMove(nFlags, pointLocal_v, &m_pictureColor2.m_image, &m_pictureColor2);
	m_pictureColor2.Refresh();
	CDialogEx::OnMouseMove(nFlags, point_v);
		return;
	}
	else
	{
		m_pictureColor2.view.SetMouseMode( CHANGE_OUT_OF_REGION);
	}

	CDialogEx::OnMouseMove(nFlags, point_v);
}


void CSetTransparentDlg::OnLButtonDown(UINT nFlags, CPoint point_v)
{
	/*
	CPoint pointLocal_v=point_v;
	ClientToScreen(&pointLocal_v);
	m_pictureColor1.ScreenToClient(&pointLocal_v);
	CRect rect;
	m_pictureColor1.GetClientRect(&rect);
	if((isInTheRange(pointLocal_v.x,rect.left,rect.right) == true) && (isInTheRange(pointLocal_v.y,rect.top,rect.bottom) == true))
	{
	m_pictureColor1.view.OnLButtonDown(nFlags, pointLocal_v, &m_pictureColor1.m_image, &m_pictureColor1);
	CDialogEx::OnLButtonDown(nFlags, point_v);
	return;
	}
	*/
	
	CDialogEx::OnLButtonDown(nFlags, point_v);
}


void CSetTransparentDlg::OnLButtonUp(UINT nFlags, CPoint point_v)
{
	/*
	CPoint pointLocal_v=point_v;
	ClientToScreen(&pointLocal_v);
	m_pictureColor1.ScreenToClient(&pointLocal_v);
	CRect rect;
	m_pictureColor1.GetClientRect(&rect);
	if((isInTheRange(pointLocal_v.x,rect.left,rect.right) == true) && (isInTheRange(pointLocal_v.y,rect.top,rect.bottom) == true))
	{
		m_pictureColor1.view.OnLButtonUp(nFlags, pointLocal_v, true, &m_pictureColor1.m_image, &m_pictureColor1,&pointLocal_v);
	CDialogEx::OnLButtonUp(nFlags, point_v);
		return;
	}
	*/
	CDialogEx::OnLButtonUp(nFlags, point_v);
}

void CSetTransparentDlg::OnBnClickedOk()
{
	UpdateData(TRUE);
	if(((CButton*)GetDlgItem(IDC_SET_TRANSPARENT_RADIO_UNIALPHA))->GetCheck()==TRUE){m_iUniAlpha = _ttoi(m_sEditUniAlpha);}


	CDialogEx::OnOK();
}


void CSetTransparentDlg::OnChangeSetTransparentEditAlpha()
{
	ImgRGB imgRGB;
	_ConvertImage(&m_image,&imgRGB);
	ImgRGB imgRGB32;
	imgRGB32.Set(imgRGB.iWidth, imgRGB.iHeight, CHANNEL_4_8RGBA);
	for(int r=0; r<imgRGB32.iHeight; r++)
	{
		for(int c=0; c<imgRGB32.iWidth; c++)
		{
			imgRGB32.byImgR[r*imgRGB32.iWidth+c]=imgRGB.byImgR[r*imgRGB32.iWidth+c];
			imgRGB32.byImgG[r*imgRGB32.iWidth+c]=imgRGB.byImgG[r*imgRGB32.iWidth+c];
			imgRGB32.byImgB[r*imgRGB32.iWidth+c]=imgRGB.byImgB[r*imgRGB32.iWidth+c];
			imgRGB32.byImgA[r*imgRGB32.iWidth+c]=_ttoi(m_sEditUniAlpha);
		}
	}
	ConvertImage(&imgRGB32,&m_imageTransparent);
	m_pictureAfter.m_image.Set(IMAGE_TYPE_CIMAGE, NULL, NULL, 0, 0, &m_imageTransparent, VALUE_IMAGE_CLIP_0_TO_255, _T("temp"));
	m_pictureAfter.Refresh();
}
