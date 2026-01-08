#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

// OpenCV
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>

// Tesseract
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>

// Project
#include "FormResult.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Media;
using namespace System::Runtime::InteropServices;
using namespace System::Text;
using namespace System::Text::RegularExpressions;

namespace MyFormApp {

	public ref class CameraForm : public System::Windows::Forms::Form
	{
	public:
		CameraForm()
		{
			InitializeComponent();
			InitializeProvinces(); // โหลดรายชื่อจังหวัด

			// 1. ตั้งค่ากล้อง
			cap = new cv::VideoCapture(0);
			if (cap->isOpened()) {
				cap->set(cv::CAP_PROP_FRAME_WIDTH, 1280);
				cap->set(cv::CAP_PROP_FRAME_HEIGHT, 720);
			}

			frame = new cv::Mat();
			referenceRoi = new cv::Mat();

			// 2. OCR Setup
			ocr = new tesseract::TessBaseAPI();
			if (ocr->Init("./tessdata", "tha+eng")) {
				MessageBox::Show("Error: Check tessdata folder!");
			}
			// ใช้โหมด Auto เพื่อให้อ่านภาพรวมได้ดีที่สุด
			ocr->SetPageSegMode(tesseract::PSM_AUTO);

			// 3. โหลดเสียง
			try {
				if (System::IO::File::Exists("Welcome.Yo.wav")) {
					welcomeSound = gcnew SoundPlayer("Welcome.Yo.wav");
					welcomeSound->LoadAsync();
				}
				else if (System::IO::File::Exists("Welcome.wav")) {
					welcomeSound = gcnew SoundPlayer("Welcome.wav");
					welcomeSound->LoadAsync();
				}

				if (System::IO::File::Exists("Pleasetrya.wav")) {
					tryAgainSound = gcnew SoundPlayer("Pleasetrya.wav");
					tryAgainSound->LoadAsync();
				}
			}
			catch (...) {}

			timer1->Start();
		}

	protected:
		~CameraForm()
		{
			if (components) delete components;
			if (cap) delete cap;
			if (frame) delete frame;
			if (referenceRoi) delete referenceRoi;
			if (ocr) { ocr->End(); delete ocr; }
		}

	private:
		System::Windows::Forms::Panel^ headerPanel;
		System::Windows::Forms::Label^ appTitleLabel;
		System::Windows::Forms::Label^ timerLabel;
		System::Windows::Forms::Panel^ footerPanel;
		System::Windows::Forms::Label^ statusLabel;
		System::Windows::Forms::PictureBox^ pictureBox1;
		System::Windows::Forms::Label^ lblError;
		System::Windows::Forms::Timer^ timer1;
		System::ComponentModel::IContainer^ components;

		cv::VideoCapture* cap;
		cv::Mat* frame;
		cv::Mat* referenceRoi;
		tesseract::TessBaseAPI* ocr;

		SoundPlayer^ welcomeSound;
		SoundPlayer^ tryAgainSound;

		bool drawing = false;
		bool isCountingDown = false;
		bool isMonitoring = false;
		System::Drawing::Point startPt;
		System::Drawing::Rectangle roiRect;
		DateTime countdownStartTime;
		DateTime parkingStartTime;
		String^ detectedPlateText = "Unknown";
		String^ detectedProvince = "";

		array<String^>^ allProvinces;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->headerPanel = (gcnew System::Windows::Forms::Panel());
			this->timerLabel = (gcnew System::Windows::Forms::Label());
			this->appTitleLabel = (gcnew System::Windows::Forms::Label());
			this->footerPanel = (gcnew System::Windows::Forms::Panel());
			this->statusLabel = (gcnew System::Windows::Forms::Label());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->lblError = (gcnew System::Windows::Forms::Label());
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->headerPanel->SuspendLayout();
			this->footerPanel->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// headerPanel
			// 
			this->headerPanel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(45)), static_cast<System::Int32>(static_cast<System::Byte>(45)),
				static_cast<System::Int32>(static_cast<System::Byte>(48)));
			this->headerPanel->Controls->Add(this->timerLabel);
			this->headerPanel->Controls->Add(this->appTitleLabel);
			this->headerPanel->Dock = System::Windows::Forms::DockStyle::Top;
			this->headerPanel->Location = System::Drawing::Point(0, 0);
			this->headerPanel->Name = L"headerPanel";
			this->headerPanel->Size = System::Drawing::Size(1024, 80);
			this->headerPanel->TabIndex = 0;
			// 
			// timerLabel
			// 
			this->timerLabel->AutoSize = true;
			this->timerLabel->Dock = System::Windows::Forms::DockStyle::Right;
			this->timerLabel->Font = (gcnew System::Drawing::Font(L"Consolas", 28, System::Drawing::FontStyle::Bold));
			this->timerLabel->ForeColor = System::Drawing::Color::LightGray;
			this->timerLabel->Location = System::Drawing::Point(836, 0);
			this->timerLabel->Name = L"timerLabel";
			this->timerLabel->Size = System::Drawing::Size(188, 45);
			this->timerLabel->TabIndex = 0;
			this->timerLabel->Text = L"00:00:00";
			// 
			// appTitleLabel
			// 
			this->appTitleLabel->AutoSize = true;
			this->appTitleLabel->Dock = System::Windows::Forms::DockStyle::Left;
			this->appTitleLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			this->appTitleLabel->ForeColor = System::Drawing::Color::White;
			this->appTitleLabel->Location = System::Drawing::Point(0, 0);
			this->appTitleLabel->Name = L"appTitleLabel";
			this->appTitleLabel->Size = System::Drawing::Size(318, 32);
			this->appTitleLabel->TabIndex = 1;
			this->appTitleLabel->Text = L"🚗 Smart Parking Monitor";
			// 
			// footerPanel
			// 
			this->footerPanel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(0)), static_cast<System::Int32>(static_cast<System::Byte>(122)),
				static_cast<System::Int32>(static_cast<System::Byte>(204)));
			this->footerPanel->Controls->Add(this->statusLabel);
			this->footerPanel->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->footerPanel->Location = System::Drawing::Point(0, 728);
			this->footerPanel->Name = L"footerPanel";
			this->footerPanel->Size = System::Drawing::Size(1024, 40);
			this->footerPanel->TabIndex = 1;
			// 
			// statusLabel
			// 
			this->statusLabel->Dock = System::Windows::Forms::DockStyle::Fill;
			this->statusLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->statusLabel->ForeColor = System::Drawing::Color::White;
			this->statusLabel->Location = System::Drawing::Point(0, 0);
			this->statusLabel->Name = L"statusLabel";
			this->statusLabel->Size = System::Drawing::Size(1024, 40);
			this->statusLabel->TabIndex = 0;
			this->statusLabel->Text = L"ℹ️ พร้อมทำงาน: วาดกรอบเพื่อเริ่ม";
			this->statusLabel->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// pictureBox1
			// 
			this->pictureBox1->BackColor = System::Drawing::Color::Black;
			this->pictureBox1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pictureBox1->Location = System::Drawing::Point(0, 80);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(1024, 648);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pictureBox1->TabIndex = 1;
			this->pictureBox1->TabStop = false;
			this->pictureBox1->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &CameraForm::MouseDown_Event);
			this->pictureBox1->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &CameraForm::MouseMove_Event);
			this->pictureBox1->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &CameraForm::MouseUp_Event);
			// 
			// lblError
			// 
			this->lblError->BackColor = System::Drawing::Color::Crimson;
			this->lblError->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->lblError->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold));
			this->lblError->ForeColor = System::Drawing::Color::White;
			this->lblError->Location = System::Drawing::Point(0, 668);
			this->lblError->Name = L"lblError";
			this->lblError->Size = System::Drawing::Size(1024, 60);
			this->lblError->TabIndex = 0;
			this->lblError->Text = L"⚠️ ไม่พบป้ายทะเบียน! กรุณาลองใหม่ (Try Again)";
			this->lblError->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->lblError->Visible = false;
			// 
			// timer1
			// 
			this->timer1->Enabled = true;
			this->timer1->Interval = 30;
			this->timer1->Tick += gcnew System::EventHandler(this, &CameraForm::Timer_Tick);
			// 
			// CameraForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 17);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(32)), static_cast<System::Int32>(static_cast<System::Byte>(32)),
				static_cast<System::Int32>(static_cast<System::Byte>(32)));
			this->ClientSize = System::Drawing::Size(1024, 768);
			this->Controls->Add(this->lblError);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->footerPanel);
			this->Controls->Add(this->headerPanel);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->Name = L"CameraForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Smart Parking Monitor System";
			this->headerPanel->ResumeLayout(false);
			this->headerPanel->PerformLayout();
			this->footerPanel->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion

		// --- Helper Functions (วางไว้บนสุด เพื่อแก้ปัญหา Identifier not found) ---

		void InitializeProvinces() {
			allProvinces = gcnew array<String^>{ "กรุงเทพมหานคร", "กระบี่", "กาญจนบุรี", "กาฬสินธุ์", "กำแพงเพชร", "ขอนแก่น", "จันทบุรี", "ฉะเชิงเทรา", "ชลบุรี", "ชัยนาท", "ชัยภูมิ", "ชุมพร", "เชียงราย", "เชียงใหม่", "ตรัง", "ตราด", "ตาก", "นครนายก", "นครปฐม", "นครพนม", "นครราชสีมา", "นครศรีธรรมราช", "นครสวรรค์", "นนทบุรี", "นราธิวาส", "น่าน", "บึงกาฬ", "บุรีรัมย์", "ปทุมธานี", "ประจวบคีรีขันธ์", "ปราจีนบุรี", "ปัตตานี", "พระนครศรีอยุธยา", "พะเยา", "พังงา", "พัทลุง", "พิจิตร", "พิษณุโลก", "เพชรบุรี", "เพชรบูรณ์", "แพร่", "ภูเก็ต", "มหาสารคาม", "มุกดาหาร", "แม่ฮ่องสอน", "ยโสธร", "ยะลา", "ร้อยเอ็ด", "ระนอง", "ระยอง", "ราชบุรี", "ลพบุรี", "ลำปาง", "ลำพูน", "เลย", "ศรีสะเกษ", "สกลนคร", "สงขลา", "สตูล", "สมุทรปราการ", "สมุทรสงคราม", "สมุทรสาคร", "สระแก้ว", "สระบุรี", "สิงห์บุรี", "สุโขทัย", "สุพรรณบุรี", "สุราษฎร์ธานี", "สุรินทร์", "หนองคาย", "หนองบัวลำภู", "อ่างทอง", "อำนาจเจริญ", "อุดรธานี", "อุตรดิตถ์", "อุทัยธานี", "อุบลราชธานี", "เบตง" };
		}

		int ComputeLevenshteinDistance(String^ s, String^ t) {
			int n = s->Length; int m = t->Length;
			if (n == 0) return m; if (m == 0) return n;
			array<int, 2>^ d = gcnew array<int, 2>(n + 1, m + 1);
			for (int i = 0; i <= n; i++) d[i, 0] = i;
			for (int j = 0; j <= m; j++) d[0, j] = j;
			for (int i = 1; i <= n; i++) {
				for (int j = 1; j <= m; j++) {
					int cost = (t[j - 1] == s[i - 1]) ? 0 : 1;
					d[i, j] = Math::Min(Math::Min(d[i - 1, j] + 1, d[i, j - 1] + 1), d[i - 1, j - 1] + cost);
				}
			}
			return d[n, m];
		}

		String^ FindBestMatchProvince(String^ input) {
			if (String::IsNullOrWhiteSpace(input)) return "ไม่ทราบจังหวัด";

			// ใช้รหัส Unicode แทน String literal แก้ปัญหา Code Page
			String^ thaiPattern = String::Format("[^{0}-{1}]", (wchar_t)0x0E00, (wchar_t)0x0E7F);
			String^ cleanInput = Regex::Replace(input, thaiPattern, "");
			if (cleanInput->Length < 2) return "ไม่ทราบจังหวัด";

			String^ bestMatch = "ไม่ทราบจังหวัด";
			int minDistance = 9999;

			for each(String ^ prov in allProvinces) {
				String^ cleanProv = Regex::Replace(prov, thaiPattern, "");
				int dist = ComputeLevenshteinDistance(cleanInput, cleanProv);
				if (dist < minDistance) {
					minDistance = dist;
					bestMatch = prov;
				}
			}
			if (minDistance <= (bestMatch->Length * 0.6)) {
				return bestMatch;
			}
			return "ไม่ทราบจังหวัด";
		}

		String^ Utf8ToString(char* text) {
			if (text == nullptr) return "";
			int len = (int)strlen(text); // แก้ Warning size_t
			if (len == 0) return "";
			array<System::Byte>^ bytes = gcnew array<System::Byte>(len);
			System::Runtime::InteropServices::Marshal::Copy((IntPtr)text, bytes, 0, len);
			return System::Text::Encoding::UTF8->GetString(bytes);
		}

		Bitmap^ MatToBitmap(const cv::Mat& img) {
			if (img.empty()) return nullptr;
			cv::Mat converted;
			cv::cvtColor(img, converted, cv::COLOR_BGR2RGB);
			int w = converted.cols; int h = converted.rows;
			Bitmap^ bmp = gcnew Bitmap(w, h, System::Drawing::Imaging::PixelFormat::Format24bppRgb);
			System::Drawing::Imaging::BitmapData^ bmpData = bmp->LockBits(System::Drawing::Rectangle(0, 0, w, h), System::Drawing::Imaging::ImageLockMode::WriteOnly, bmp->PixelFormat);
			for (int i = 0; i < h; i++) {
				memcpy((unsigned char*)bmpData->Scan0.ToPointer() + (i * bmpData->Stride), converted.ptr(i), w * 3);
			}
			bmp->UnlockBits(bmpData);
			return bmp;
		}

		cv::Rect ToCvRect(System::Drawing::Rectangle rect, int matWidth, int matHeight) {
			if (rect.Width <= 0 || rect.Height <= 0) return cv::Rect(0, 0, 0, 0);
			float scaleX = (float)matWidth / (float)pictureBox1->Width;
			float scaleY = (float)matHeight / (float)pictureBox1->Height;
			return cv::Rect((int)(rect.X * scaleX), (int)(rect.Y * scaleY),
				(int)(rect.Width * scaleX), (int)(rect.Height * scaleY));
		}

		// ✅ ฟังก์ชันเช็ควัตถุ (วางก่อน Timer_Tick)
		bool HasObjectLeft(const cv::Mat& currentFrame, cv::Rect roi) {
			if (referenceRoi->empty() || roi.area() <= 0) return false;
			// เช็คขอบเขตป้องกัน Crash
			if (roi.x < 0 || roi.y < 0 || roi.x + roi.width > currentFrame.cols || roi.y + roi.height > currentFrame.rows) return false;

			cv::Mat currentRoi = currentFrame(roi);
			if (currentRoi.size() != referenceRoi->size()) return false;

			cv::Mat grayRef, grayCur;
			cv::cvtColor(*referenceRoi, grayRef, cv::COLOR_BGR2GRAY);
			cv::cvtColor(currentRoi, grayCur, cv::COLOR_BGR2GRAY);
			cv::Mat diff;
			cv::absdiff(grayRef, grayCur, diff);
			cv::Scalar meanDiff = cv::mean(diff);
			return (meanDiff.val[0] > 50.0);
		}

		void PlaySoundSafe(SoundPlayer^ player) {
			try { if (player != nullptr) player->Play(); }
			catch (...) {}
		}

		void ResetCameraState() {
			drawing = false;
			isCountingDown = false;
			isMonitoring = false;
			roiRect = System::Drawing::Rectangle(0, 0, 0, 0);
			statusLabel->Text = L"ℹ️ พร้อมทำงาน: วาดกรอบเพื่อเริ่ม";
			statusLabel->BackColor = System::Drawing::Color::Transparent;
			detectedPlateText = "Unknown";
			detectedProvince = "";
			if (referenceRoi) referenceRoi->release();
		}

		// 🔥 ฟังก์ชันอ่าน OCR ใหม่: กรองเฉพาะ ก-ฮ และ 0-9 🔥
		void PerformTargetedOCR(cv::Mat roiImg, String^% outPlate, String^% outProv) {
			outPlate = "";
			outProv = "ไม่ทราบจังหวัด";
			if (roiImg.empty()) return;

			cv::Mat gray, binary;
			cv::cvtColor(roiImg, gray, cv::COLOR_BGR2GRAY);
			// ใช้ Adaptive Threshold เพื่อแก้ปัญหาแสงสะท้อนบนหน้าจอ (ดีกว่า Otsu เดิม)
			cv::adaptiveThreshold(gray, binary, 255, cv::ADAPTIVE_THRESH_GAUSSIAN_C, cv::THRESH_BINARY, 11, 2);

			ocr->SetVariable("tessedit_char_whitelist", "");
			ocr->SetImage(binary.data, binary.cols, binary.rows, 1, binary.step);
			char* txt = ocr->GetUTF8Text();
			String^ fullText = Utf8ToString(txt);
			delete[] txt;

			// Regex ภาษาไทย (Safe Mode Unicode)
			String^ thaiPattern = String::Format("[{0}-{1}]+", (wchar_t)0x0E00, (wchar_t)0x0E7F);

			array<String^>^ lines = fullText->Split(gcnew array<Char>{'\n'}, StringSplitOptions::RemoveEmptyEntries);
			for each(String ^ line in lines) {
				String^ clean = line->Trim();

				// 1. หาเลขทะเบียน (0-9 อย่างน้อย 2 ตัว) -> แก้ปัญหา If 8855
				if (Regex::IsMatch(clean, "[0-9]{2,}")) {
					outPlate = clean;
				}

				// 2. หาจังหวัด (ก-ฮ) -> ถ้าเจอให้เทียบจังหวัด
				else if (Regex::IsMatch(clean, thaiPattern) && clean->Length > 2) {
					String^ matched = FindBestMatchProvince(clean);
					if (matched != "ไม่ทราบจังหวัด") {
						outProv = matched;
					}
				}
			}

			// 3. (Extra) ถ้ายังไม่เจอจังหวัด ลองตัดภาพส่วนล่างมาอ่านซ้ำ
			if (outProv == "ไม่ทราบจังหวัด") {
				int h = binary.rows;
				int cropH = (int)(h * 0.35); // 35% ล่าง
				int startY = h - cropH;
				if (startY > 0 && cropH > 10) {
					cv::Rect botRect(0, startY, binary.cols, cropH);
					cv::Mat botImg = binary(botRect);
					// เติมขอบขาว
					cv::Mat botPadded;
					cv::copyMakeBorder(botImg, botPadded, 10, 10, 10, 10, cv::BORDER_CONSTANT, cv::Scalar(255));

					ocr->SetImage(botPadded.data, botPadded.cols, botPadded.rows, 1, botPadded.step);
					char* pText = ocr->GetUTF8Text();
					String^ botText = Utf8ToString(pText);
					delete[] pText;

					String^ matchedBot = FindBestMatchProvince(botText);
					if (matchedBot != "ไม่ทราบจังหวัด") outProv = matchedBot;
				}
			}
		}

		void Timer_Tick(Object^ sender, EventArgs^ e) {
			if (!cap->isOpened()) return;
			(*cap) >> (*frame); if (frame->empty()) return;

			if (isCountingDown) {
				TimeSpan wait = DateTime::Now - countdownStartTime;
				statusLabel->Text = L"⏳ กำลังอ่านค่า... " + (2.0 - wait.TotalSeconds).ToString("F1");
				statusLabel->BackColor = System::Drawing::Color::DarkOrange;
				cv::Rect r = ToCvRect(roiRect, frame->cols, frame->rows);
				if (r.width > 0) cv::rectangle(*frame, r, cv::Scalar(0, 0, 255), 3);

				if (wait.TotalSeconds >= 2.0) {
					isCountingDown = false;
					cv::Rect rFinal = ToCvRect(roiRect, frame->cols, frame->rows);

					// ✅✅ แก้ SEHException: ตรวจสอบขอบเขตภาพให้ชัวร์ก่อน Crop ✅✅
					if (rFinal.x < 0) rFinal.x = 0;
					if (rFinal.y < 0) rFinal.y = 0;
					if (rFinal.x + rFinal.width > frame->cols) rFinal.width = frame->cols - rFinal.x;
					if (rFinal.y + rFinal.height > frame->rows) rFinal.height = frame->rows - rFinal.y;

					if (rFinal.width > 0 && rFinal.height > 0) {
						(*frame)(rFinal).copyTo(*referenceRoi);

						// เรียกใช้ฟังก์ชันที่แก้แล้ว (กรองเฉพาะ ก-ฮ และ 0-9)
						PerformTargetedOCR(*referenceRoi, detectedPlateText, detectedProvince);

						if (!String::IsNullOrWhiteSpace(detectedPlateText) && detectedPlateText->Length >= 2) {
							PlaySoundSafe(welcomeSound);
							lblError->Visible = false;
							isMonitoring = true;
							parkingStartTime = DateTime::Now;
							statusLabel->Text = L"✅ เจอแล้ว: " + detectedPlateText;
							statusLabel->BackColor = System::Drawing::Color::SeaGreen;
						}
						else {
							PlaySoundSafe(tryAgainSound);
							lblError->Visible = true;
							ResetCameraState();
						}
					}
					else {
						ResetCameraState();
					}
				}
			}
			else if (isMonitoring) {
				TimeSpan el = DateTime::Now - parkingStartTime;
				timerLabel->Text = String::Format("{0:00}:{1:00}:{2:00}", el.Hours, el.Minutes, el.Seconds);
				timerLabel->ForeColor = System::Drawing::Color::Lime;

				cv::Rect rCheck = ToCvRect(roiRect, frame->cols, frame->rows);
				// ใส่ Check boundary ตรงนี้ด้วยกันเหนียว
				if (rCheck.x >= 0 && rCheck.y >= 0 && rCheck.x + rCheck.width <= frame->cols && rCheck.y + rCheck.height <= frame->rows) {
					if (HasObjectLeft(*frame, rCheck)) {
						isMonitoring = false;
						Bitmap^ finalPlateImg = MatToBitmap(*referenceRoi);
						FormResult^ frm = gcnew FormResult(parkingStartTime, DateTime::Now, detectedPlateText, detectedProvince, finalPlateImg);
						frm->Owner = this;
						frm->FormClosed += gcnew FormClosedEventHandler(this, &CameraForm::OnResultFormClosed);
						this->Hide(); frm->Show();
					}
					cv::rectangle(*frame, rCheck, cv::Scalar(0, 255, 0), 3);

					std::string plateStr = "";
					IntPtr pPlate = Marshal::StringToHGlobalAnsi(detectedPlateText);
					plateStr = (char*)pPlate.ToPointer();
					Marshal::FreeHGlobal(pPlate);
					cv::putText(*frame, plateStr, cv::Point(rCheck.x, rCheck.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(0, 255, 0), 2);
				}
				else {
					// ถ้ากรอบหลุดจอ ให้หยุด Monitor
					isMonitoring = false;
					ResetCameraState();
				}
			}
			else if (drawing && roiRect.Width > 0) {
				cv::rectangle(*frame, ToCvRect(roiRect, frame->cols, frame->rows), cv::Scalar(255, 255, 0), 2);
			}

			if (pictureBox1->Image) delete pictureBox1->Image;
			Bitmap^ bmp = gcnew Bitmap(frame->cols, frame->rows, (int)frame->step, System::Drawing::Imaging::PixelFormat::Format24bppRgb, IntPtr(frame->data));
			pictureBox1->Image = bmp;
		}

		void OnResultFormClosed(Object^ sender, FormClosedEventArgs^ e) {
			this->ResetCameraState();
			this->Show();
		}

		void MouseDown_Event(Object^ sender, MouseEventArgs^ e) {
			if (!isMonitoring && !isCountingDown) {
				lblError->Visible = false; drawing = true;
				startPt = e->Location; roiRect = System::Drawing::Rectangle(0, 0, 0, 0);
			}
		}
		void MouseMove_Event(Object^ sender, MouseEventArgs^ e) {
			if (drawing) {
				int x = Math::Min(startPt.X, e->X); int y = Math::Min(startPt.Y, e->Y);
				roiRect = System::Drawing::Rectangle(x, y, Math::Abs(startPt.X - e->X), Math::Abs(startPt.Y - e->Y));
			}
		}
		void MouseUp_Event(Object^ sender, MouseEventArgs^ e) {
			if (drawing) {
				drawing = false;
				if (roiRect.Width > 20 && roiRect.Height > 20) {
					isCountingDown = true;
					countdownStartTime = DateTime::Now;
					statusLabel->Text = L"⏳ กำลังอ่านค่า...";
				}
				else {
					statusLabel->Text = L"❌ กรอบเล็กเกินไป"; roiRect = System::Drawing::Rectangle(0, 0, 0, 0);
				}
			}
		}
	};
}