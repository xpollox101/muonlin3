#include "stdafx.h"
#include "CGMProtect.h"
#include "NewUISystem.h"
#include "DSPlaySound.h"
#include "CBInterface.h"
#include "CustomEventTime.h"
#include "NewUIMenuUser.h"
#include "NewUIScrollBar.h" // <-- thêm include cho ScrollBar
#include <CB_HuyDongExc.h>

// --- Thanh cuộn cho menu user
SEASON3B::CNewUIScrollBar* g_MenuScroll = nullptr;
SEASON3B::CNewUIMenuUser::CNewUIMenuUser()
{
	m_pNewUIMng = NULL;
	m_Pos.x = 0;
	m_Pos.y = 0;
}

SEASON3B::CNewUIMenuUser::~CNewUIMenuUser()
{
	Release();
}

bool SEASON3B::CNewUIMenuUser::Create(CNewUIManager* pNewUIMng, float x, float y)
{
	bool Success = false;

	if (pNewUIMng)
	{
		m_pNewUIMng = pNewUIMng;

		m_pNewUIMng->AddUIObj(INTERFACE_CUSTOM_MENU, this);

		this->LoadImages();

		this->SetPos(x, y);

		this->Show(false);

		Success = true;
	}
	return Success;
}

void SEASON3B::CNewUIMenuUser::Release()
{
	if (m_pNewUIMng)
	{
		m_pNewUIMng->RemoveUIObj(this);

		this->UnloadImages();
	}
}

void SEASON3B::CNewUIMenuUser::SetPos(float x, float y)
{
	m_Pos.x = x;
	m_Pos.y = y;
}

void SEASON3B::CNewUIMenuUser::LoadImages()
{
	LoadBitmap("Interface\\HUD\\top_back_3.tga", IMAGE_TOP_BACK3, GL_LINEAR);
}

void SEASON3B::CNewUIMenuUser::UnloadImages()
{
	DeleteBitmap(IMAGE_TOP_BACK3);
}

bool SEASON3B::CNewUIMenuUser::UpdateKeyEvent()
{
	if (IsVisible() == true)
	{
		if (SEASON3B::IsPress(VK_ESCAPE))
		{
			g_pNewUISystem->Hide(INTERFACE_CUSTOM_MENU);
			return false;
		}
	}
	return true;
}

bool SEASON3B::CNewUIMenuUser::UpdateMouseEvent()
{
	float RenderFrameX = m_Pos.x;
	float RenderFrameY = m_Pos.y;

	// Cập nhật con lăn nếu có thanh cuộn
	if (g_MenuScroll)
		g_MenuScroll->UpdateWheelEvent();

	// Nếu chuột nằm trong vùng khung menu
	if (SEASON3B::CheckMouseIn(RenderFrameX, RenderFrameY, 214.f, 230.f))
	{
		// Nút X đóng
		if (SEASON3B::CheckMouseIn(RenderFrameX + 192.f, RenderFrameY + 3.5f, 19.f, 19.f)
			&& SEASON3B::IsRelease(VK_LBUTTON))
		{
			g_pNewUISystem->Hide(INTERFACE_CUSTOM_MENU);
			return false;
		}

		// Tính vị trí scroll offset (chỉ áp dụng cho phần nút bên dưới)
		float ScrollOffset = (g_MenuScroll ? g_MenuScroll->GetCurPos() * 30.0f : 0.0f);

		// Bắt đầu phần nút (sau header 55px)
		RenderFrameY += 55;

		// --- Sự kiện
		if (gmProtect->MenuButtonEventTime)
		{
			if (SEASON3B::CheckMouseIn(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108.0, 25.0)
				&& SEASON3B::IsRelease(VK_LBUTTON))
			{
				g_CustomEventTime->OnOffWindow();
				g_pNewUISystem->Hide(INTERFACE_CUSTOM_MENU);
				PlayBuffer(SOUND_CLICK01);
				return false;
			}
			RenderFrameY += 30;
		}

		// --- Mua VIP
		if (gmProtect->MenuButtonVipShop)
		{
			if (SEASON3B::CheckMouseIn(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108.0, 25.0)
				&& SEASON3B::IsRelease(VK_LBUTTON))
			{
				if (gmProtect->WindowsVipShop)
					g_pNewUISystem->Show(INTERFACE_SHOW_VIP);

				PlayBuffer(SOUND_CLICK01);
				return false;
			}
			RenderFrameY += 30;
		}

		// --- Bảng xếp hạng
		if (gmProtect->MenuButtonRankTop)
		{
			if (SEASON3B::CheckMouseIn(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108.0, 25.0)
				&& SEASON3B::IsRelease(VK_LBUTTON))
			{
				if (gmProtect->WindowsRankTop)
					g_pNewUISystem->Show(INTERFACE_RANKING_TOP);

				PlayBuffer(SOUND_CLICK01);
				return false;
			}
			RenderFrameY += 30;
		}

		// --- Lệnh Ingame
		if (gmProtect->MenuButtonCommand)
		{
			if (SEASON3B::CheckMouseIn(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108.0, 25.0)
				&& SEASON3B::IsRelease(VK_LBUTTON))
			{
				//gCBHuyDongExc->OpenWindow();
				if (gmProtect->WindowsCommand)
					g_pNewUISystem->Show(INTERFACE_COMMAND_LIST);
				
				PlayBuffer(SOUND_CLICK01);
				return false;
			}
			RenderFrameY += 30;
		}

		// --- Options
		if (gmProtect->MenuButtonOptions)
		{
			if (SEASON3B::CheckMouseIn(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108.0, 25.0)
				&& SEASON3B::IsRelease(VK_LBUTTON))
			{
				g_pNewUISystem->Hide(INTERFACE_CUSTOM_MENU);
				g_pNewUISystem->Show(INTERFACE_OPTION);
				PlayBuffer(SOUND_CLICK01);
				return false;
			}
			RenderFrameY += 30;
		}
		
		if (gmProtect->MenuButtonMocNap)
		{
			if (SEASON3B::CheckMouseIn(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108.0, 25.0)
				&& SEASON3B::IsRelease(VK_LBUTTON))
			{
				g_pNewUIMocNap->Show(true);                  // ✅ Bật UI Mốc Nạp
				g_pNewUIMocNap->IsVisibleWindow();           // ✅ Gửi request + load data
				g_pNewUISystem->Hide(INTERFACE_CUSTOM_MENU); // Ẩn menu chính
				PlayBuffer(SOUND_CLICK01);
				return false;
			}
			RenderFrameY += 30;
		}


		if (gmProtect->MenuButtonVongQuay)
		{
			if (SEASON3B::CheckMouseIn(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108.0, 25.0)
				&& SEASON3B::IsRelease(VK_LBUTTON))
			{
				g_pCBInterface->OpenWindowVongQuay();        // ✅ Gọi hàm mở vòng quay
				g_pNewUISystem->Hide(INTERFACE_CUSTOM_MENU); // Ẩn menu chính
				PlayBuffer(SOUND_CLICK01);                   // Âm thanh click
				return false;
			}
			RenderFrameY += 30;
		}


		// --- Lệnh Ingame
		if (gmProtect->MenuButtonHuyExl)
		{
			if (SEASON3B::CheckMouseIn(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108.0, 25.0)
				&& SEASON3B::IsRelease(VK_LBUTTON))
			{
				gCBHuyDongExc->OpenWindow();
				//if (gmProtect->WindowsCommand)
				//	g_pNewUISystem->Show(INTERFACE_COMMAND_LIST);

				PlayBuffer(SOUND_CLICK01);
				return false;
			}
			RenderFrameY += 30;
		}

		
	}

	return !SEASON3B::CheckMouseIn(m_Pos.x, m_Pos.y, 214.f, 230.f);
}


// ------------------- Vẽ tiêu đề cố định -------------------
void SEASON3B::CNewUIMenuUser::RenderTitle()
{
	g_pRenderText->SetBgColor(0);
	g_pRenderText->SetFont(g_hFontBold);
	g_pRenderText->SetTextColor(CLRDW_WHITE);

	// Dòng tiêu đề "System Menu"
	g_pRenderText->RenderFont(m_Pos.x + 12, m_Pos.y + 10, GlobalText[3450], 0, 0, RT3_SORT_LEFT);
}


// ------------------- Vẽ phần text trong danh sách (có scroll) -------------------
void SEASON3B::CNewUIMenuUser::RenderTexteList()
{
	float RenderFrameX = m_Pos.x;
	float RenderFrameY = m_Pos.y + 55; // phần danh sách bắt đầu dưới header

	float ScrollOffset = (g_MenuScroll ? g_MenuScroll->GetCurPos() * 30.0f : 0.0f);

	g_pRenderText->SetBgColor(0);
	g_pRenderText->SetFont(g_hFontBold);
	g_pRenderText->SetTextColor(CLRDW_WHITE);

	if (gmProtect->MenuButtonEventTime)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[25], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonVipShop)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[26], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonRankTop)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[27], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonCommand)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[28], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonOptions)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[44], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonMocNap)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[29], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonVongQuay)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[30], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonHuyExl)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[31], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

}




bool SEASON3B::CNewUIMenuUser::Render()
{
	EnableAlphaTest(true);
	glColor4f(1.f, 1.f, 1.f, 1.f);

	// --- Vẽ nền ---
	RenderFrame();

	// --- Vẽ tiêu đề (không bị cắt) ---
	RenderTitle();

	// --- Tính toán nút và scrollbar ---
	int totalButtons = 0;
	if (gmProtect->MenuButtonEventTime) totalButtons++;
	if (gmProtect->MenuButtonVipShop) totalButtons++;
	if (gmProtect->MenuButtonRankTop) totalButtons++;
	if (gmProtect->MenuButtonCommand) totalButtons++;
	if (gmProtect->MenuButtonOptions) totalButtons++;
	if (gmProtect->MenuButtonMocNap) totalButtons++;
	if (gmProtect->MenuButtonVongQuay) totalButtons++;
	if (gmProtect->MenuButtonHuyExl) totalButtons++;




	totalButtons += 5; // test thêm 5 nút
	int visibleButtons = 8;
	int maxScroll = (totalButtons > visibleButtons) ? (totalButtons - visibleButtons) : 0;

	if (g_MenuScroll == NULL)
	{
		g_MenuScroll = new SEASON3B::CNewUIScrollBar();
		g_MenuScroll->Create(m_Pos.x + 200.0f, m_Pos.y + 55.0f, 130);
	}

	if (maxScroll > 0)
	{
		g_MenuScroll->SetMaxPos(maxScroll);
		g_MenuScroll->MouseWheelWindow = SEASON3B::CheckMouseIn(
			m_Pos.x, m_Pos.y + 50.0f, 214.f, 180.f
		);
	}

	// --- Thiết lập vùng cắt (chỉ phần danh sách) ---
	GLint viewport[4];
	glGetIntegerv(GL_VIEWPORT, viewport);
	int screenHeight = viewport[3];

	int clipX = (int)m_Pos.x + 5;
	int clipY = (int)(m_Pos.y + 90);
	int clipW = 350;
	int clipH = 180;

	glEnable(GL_SCISSOR_TEST);
	glScissor(clipX, screenHeight - (clipY + clipH), clipW, clipH);

	// --- Render phần cuộn ---
	RenderButtons();
	RenderTexteList();

	glDisable(GL_SCISSOR_TEST);

	// --- Render thanh cuộn ---
	if (maxScroll > 0 && g_MenuScroll)
	{
		g_MenuScroll->Render();
		g_MenuScroll->UpdateMouseEvent();
		g_MenuScroll->Update();
		g_MenuScroll->UpdateWheelEvent();
	}

	DisableAlphaBlend();
	return true;
}


//bool SEASON3B::CNewUIMenuUser::Render()
//{
//	EnableAlphaTest(true);
//	glColor4f(1.f, 1.f, 1.f, 1.f);
//
//	// --- Vẽ khung nền ---
//	RenderFrame();
//
//	// --- Đếm số nút hiển thị ---
//	int totalButtons = 0;
//	if (gmProtect->MenuButtonEventTime) totalButtons++;
//	if (gmProtect->MenuButtonVipShop) totalButtons++;
//	if (gmProtect->MenuButtonRankTop) totalButtons++;
//	if (gmProtect->MenuButtonCommand) totalButtons++;
//	if (gmProtect->MenuButtonOptions) totalButtons++;
//	
//	if (gmProtect->MenuButtonOptions) totalButtons++;
//	if (gmProtect->MenuButtonOptions) totalButtons++;
//	if (gmProtect->MenuButtonOptions) totalButtons++;
//	if (gmProtect->MenuButtonOptions) totalButtons++;
//	if (gmProtect->MenuButtonOptions) totalButtons++;
//
//	// Giả lập thêm 5 nút Options (test scroll)
//	totalButtons += 5;
//
//	int visibleButtons = 10; // số nút hiển thị trong khung
//	int maxScroll = (totalButtons > visibleButtons) ? (totalButtons - visibleButtons) : 0;
//
//	// --- Khởi tạo thanh cuộn nếu chưa có ---
//	if (g_MenuScroll == NULL)
//	{
//		g_MenuScroll = new SEASON3B::CNewUIScrollBar();
//		g_MenuScroll->Create(m_Pos.x + 200.0f, m_Pos.y + 55.0f, 130); // x,y,height
//	}
//
//	// --- Cập nhật thông tin cuộn ---
//	if (maxScroll > 0)
//	{
//		g_MenuScroll->SetMaxPos(maxScroll);
//		g_MenuScroll->MouseWheelWindow = SEASON3B::CheckMouseIn(
//			m_Pos.x, m_Pos.y + 50.0f, 214.f, 180.f
//		);
//	}
//
//	// --- Bắt đầu cắt vùng hiển thị ---
//	glEnable(GL_SCISSOR_TEST);
//
//	// ✅ Lấy viewport thật của OpenGL
//	GLint viewport[4];
//	glGetIntegerv(GL_VIEWPORT, viewport);
//	int screenHeight = viewport[3]; // Chiều cao khung nhìn thật
//
//	// --- Cấu hình vùng cắt (tùy theo UI Menu User) ---
//	int clipX = (int)m_Pos.x + 5;       // lề trái
//	int clipY = (int)(m_Pos.y + 90);    // ↑ nâng vùng lên 5px so với trước
//	int clipW = 350;                    // bề rộng vùng cắt
//	int clipH = 180;                    // ↑ tăng chiều cao thêm 5px
//
//	// ✅ Công thức đảo trục Y chính xác cho Season 5.x
//	glScissor(clipX, screenHeight - (clipY + clipH) - 1, clipW, clipH + 2);
//
//	// --- Render phần nội dung ---
//	RenderButtons();
//	RenderTexte();
//
//	glDisable(GL_SCISSOR_TEST);
//
//	// --- Vẽ thanh cuộn (nếu có) ---
//	if (maxScroll > 0 && g_MenuScroll)
//	{
//		g_MenuScroll->Render();
//		g_MenuScroll->UpdateMouseEvent();
//		g_MenuScroll->Update();
//		g_MenuScroll->UpdateWheelEvent();
//	}
//
//	DisableAlphaBlend();
//	return true;
//}
//

bool SEASON3B::CNewUIMenuUser::Update()
{
	return true;
}

float SEASON3B::CNewUIMenuUser::GetLayerDepth()
{
	return 10.0f;
}

void SEASON3B::CNewUIMenuUser::OpenningProcess()
{
}

void SEASON3B::CNewUIMenuUser::ClosingProcess()
{
}

void SEASON3B::CNewUIMenuUser::RenderFrame()
{
	float x = m_Pos.x;
	float y = m_Pos.y;

	RenderImageF(IMAGE_TOP_BACK3, x, y, 214.f, 230.f, 0.0, 0.0, 854.0, 917.0); //-- background
}

void SEASON3B::CNewUIMenuUser::RenderTexte()
{
	float RenderFrameX = m_Pos.x;
	float RenderFrameY = m_Pos.y;

	// Thiết lập font chữ
	g_pRenderText->SetBgColor(0);
	g_pRenderText->SetFont(g_hFontBold);
	g_pRenderText->SetTextColor(CLRDW_WHITE);

	// --- Tiêu đề cố định ---
	g_pRenderText->RenderFont(RenderFrameX + 12, RenderFrameY + 10, GlobalText[3450], 0, 0, RT3_SORT_LEFT);

	// --- Bắt đầu phần nội dung có thể cuộn ---
	float ScrollOffset = (g_MenuScroll ? g_MenuScroll->GetCurPos() * 30.0f : 0.0f);
	RenderFrameY += 55; // khoảng cách từ header xuống danh sách nút

	// Các dòng text di chuyển theo scroll
	if (gmProtect->MenuButtonEventTime)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[25], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonVipShop)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[26], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonRankTop)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[27], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonCommand)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[28], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonOptions)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[44], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonMocNap)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[29], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}
	if (gmProtect->MenuButtonVongQuay)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[30], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

	if (gmProtect->MenuButtonHuyExl)
	{
		g_pRenderText->RenderText(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, TextGlobal[30], 108, 25, RT3_SORT_CENTER);
		RenderFrameY += 30;
	}

}

void SEASON3B::CNewUIMenuUser::RenderButtons()
{
	float RenderFrameX = m_Pos.x;
	float RenderFrameY = m_Pos.y;

	// Tính offset cuộn chuột
	float ScrollOffset = (g_MenuScroll ? g_MenuScroll->GetCurPos() * 30.0f : 0.0f);

	// Bắt đầu phần nút sau header
	RenderFrameY += 55;

	// --- Nút Sự Kiện ---
	if (gmProtect->MenuButtonEventTime)
	{
		RenderButton(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108, 25);
		RenderFrameY += 30;
	}

	// --- Nút Mua VIP ---
	if (gmProtect->MenuButtonVipShop)
	{
		RenderButton(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108, 25);
		RenderFrameY += 30;
	}

	// --- Nút Bảng Xếp Hạng ---
	if (gmProtect->MenuButtonRankTop)
	{
		RenderButton(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108, 25);
		RenderFrameY += 30;
	}

	// --- Nút Lệnh Ingame ---
	if (gmProtect->MenuButtonCommand)
	{
		RenderButton(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108, 25);
		RenderFrameY += 30;
	}

	// --- Nút Options ---
	if (gmProtect->MenuButtonOptions)
	{
		RenderButton(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108, 25);
		RenderFrameY += 30;
	}

	// --- Nút Mốc Nạp ---
	if (gmProtect->MenuButtonMocNap)
	{
		RenderButton(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108, 25);
		RenderFrameY += 30;
	}

	// --- Nút Vòng Quay ---
	if (gmProtect->MenuButtonVongQuay)
	{
		RenderButton(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108, 25);
		RenderFrameY += 30;
	}

	// --- Nút Hủy Exl ---
	if (gmProtect->MenuButtonHuyExl)
	{
		RenderButton(RenderFrameX + 53.f, RenderFrameY - ScrollOffset, 108, 25);
		RenderFrameY += 30;
	}

	EndRenderColor();
}

void SEASON3B::CNewUIMenuUser::RenderButton(float x, float y, float width, float height)
{
	if (SEASON3B::CheckMouseIn(x, y, width, height))
	{
		glColor4ub(0x3b, 0x42, 0x7c, 0xFF);

		if (MouseLButton)
		{
			glColor4ub(0x22, 0x27, 0x49, 0xFF);
		}
	}
	else
	{
		glColor4ub(0x2b, 0x30, 0x5f, 0xFF);
	}
	RenderColor(x, y, width, height, 0.0, 0);


	glColor4ub(0x40, 0x48, 0x8e, 0xFF);

	RenderColor(x, y, width, 1, 0.0, 0);
	RenderColor(x, y, 1, height, 0.0, 0);
	RenderColor(x, y + height - 1, width, 1, 0.0, 0);
	RenderColor(x + width - 1, y, 1, height, 0.0, 0);
}
