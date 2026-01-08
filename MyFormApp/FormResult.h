#pragma once

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Media;
using namespace System::Drawing::Drawing2D;

namespace MyFormApp {

	public ref class FormResult : public System::Windows::Forms::Form
	{
	public:
		FormResult(DateTime start, DateTime end, String^ plate, String^ prov, Bitmap^ plateImg)
		{
			InitializeComponent();

			timeIn = start;
			timeOut = end;
			plateNumber = plate;
			provinceName = prov;

			if (plateImg != nullptr) {
				this->pbPlateImage->Image = plateImg;
			}

			try {
				if (System::IO::File::Exists("Thankyou.wav")) {
					thankPlayer = gcnew SoundPlayer("Thankyou.wav");
					thankPlayer->LoadAsync();
				}
			}
			catch (...) {}
		}

	protected:
		~FormResult()
		{
			if (components) delete components;
		}

	private:
		System::Windows::Forms::Panel^ headerPanel;
		System::Windows::Forms::Label^ lblTitle;

		System::Windows::Forms::PictureBox^ pbPlateImage;
		System::Windows::Forms::Label^ lblPlateValue;
		System::Windows::Forms::Label^ lblProvince;

		System::Windows::Forms::Panel^ infoCard;
		System::Windows::Forms::Label^ lblTimeIn;
		System::Windows::Forms::Label^ lblTimeOut;
		System::Windows::Forms::Label^ lblDuration;
		System::Windows::Forms::Label^ lblCalcDetail;
		System::Windows::Forms::Label^ lineSeparator;

		System::Windows::Forms::Panel^ priceCard;
		System::Windows::Forms::Label^ lblTotalFeeValue;
		System::Windows::Forms::Label^ lblTotalFeeHeader;
		System::Windows::Forms::Label^ lblUnit;

		System::Windows::Forms::Button^ btnConfirm;

		DateTime timeIn;
		DateTime timeOut;
		String^ plateNumber;
		String^ provinceName;
		SoundPlayer^ thankPlayer;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->headerPanel = (gcnew System::Windows::Forms::Panel());
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->pbPlateImage = (gcnew System::Windows::Forms::PictureBox());
			this->lblPlateValue = (gcnew System::Windows::Forms::Label());
			this->lblProvince = (gcnew System::Windows::Forms::Label());
			this->infoCard = (gcnew System::Windows::Forms::Panel());
			this->lblCalcDetail = (gcnew System::Windows::Forms::Label());
			this->lblDuration = (gcnew System::Windows::Forms::Label());
			this->lineSeparator = (gcnew System::Windows::Forms::Label());
			this->lblTimeOut = (gcnew System::Windows::Forms::Label());
			this->lblTimeIn = (gcnew System::Windows::Forms::Label());
			this->priceCard = (gcnew System::Windows::Forms::Panel());
			this->lblUnit = (gcnew System::Windows::Forms::Label());
			this->lblTotalFeeValue = (gcnew System::Windows::Forms::Label());
			this->lblTotalFeeHeader = (gcnew System::Windows::Forms::Label());
			this->btnConfirm = (gcnew System::Windows::Forms::Button());
			this->headerPanel->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbPlateImage))->BeginInit();
			this->infoCard->SuspendLayout();
			this->priceCard->SuspendLayout();
			this->SuspendLayout();
			// 
			// headerPanel
			// 
			this->headerPanel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(40)), static_cast<System::Int32>(static_cast<System::Byte>(40)),
				static_cast<System::Int32>(static_cast<System::Byte>(40)));
			this->headerPanel->Controls->Add(this->lblTitle);
			this->headerPanel->Dock = System::Windows::Forms::DockStyle::Top;
			this->headerPanel->Location = System::Drawing::Point(0, 0);
			this->headerPanel->Margin = System::Windows::Forms::Padding(3, 2, 3, 2);
			this->headerPanel->Name = L"headerPanel";
			this->headerPanel->Size = System::Drawing::Size(429, 54);
			this->headerPanel->TabIndex = 6;
			// 
			// lblTitle
			// 
			this->lblTitle->Dock = System::Windows::Forms::DockStyle::Fill;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI Light", 20));
			this->lblTitle->ForeColor = System::Drawing::Color::White;
			this->lblTitle->Location = System::Drawing::Point(0, 0);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(429, 54);
			this->lblTitle->TabIndex = 0;
			this->lblTitle->Text = L"PAYMENT SUMMARY";
			this->lblTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// pbPlateImage
			// 
			this->pbPlateImage->BackColor = System::Drawing::Color::Black;
			this->pbPlateImage->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pbPlateImage->Location = System::Drawing::Point(86, 58);
			this->pbPlateImage->Margin = System::Windows::Forms::Padding(3, 2, 3, 2);
			this->pbPlateImage->Name = L"pbPlateImage";
			this->pbPlateImage->Size = System::Drawing::Size(250, 70);
			this->pbPlateImage->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pbPlateImage->TabIndex = 5;
			this->pbPlateImage->TabStop = false;
			// 
			// lblPlateValue
			// 
			this->lblPlateValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 36, System::Drawing::FontStyle::Bold));
			this->lblPlateValue->ForeColor = System::Drawing::Color::White;
			this->lblPlateValue->Location = System::Drawing::Point(86, 130);
			this->lblPlateValue->Name = L"lblPlateValue";
			this->lblPlateValue->Size = System::Drawing::Size(250, 60);
			this->lblPlateValue->TabIndex = 4;
			this->lblPlateValue->Text = L"---";
			this->lblPlateValue->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->lblPlateValue->Click += gcnew System::EventHandler(this, &FormResult::lblPlateValue_Click);
			// 
			// lblProvince
			// 
			this->lblProvince->Font = (gcnew System::Drawing::Font(L"Tahoma", 18));
			this->lblProvince->ForeColor = System::Drawing::Color::LightGray;
			this->lblProvince->Location = System::Drawing::Point(12, 190);
			this->lblProvince->Name = L"lblProvince";
			this->lblProvince->Size = System::Drawing::Size(400, 35);
			this->lblProvince->TabIndex = 3;
			this->lblProvince->Text = L"---";
			this->lblProvince->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->lblProvince->Click += gcnew System::EventHandler(this, &FormResult::lblProvince_Click);
			// 
			// infoCard
			// 
			this->infoCard->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(35)), static_cast<System::Int32>(static_cast<System::Byte>(35)),
				static_cast<System::Int32>(static_cast<System::Byte>(35)));
			this->infoCard->Controls->Add(this->lblCalcDetail);
			this->infoCard->Controls->Add(this->lblDuration);
			this->infoCard->Controls->Add(this->lineSeparator);
			this->infoCard->Controls->Add(this->lblTimeOut);
			this->infoCard->Controls->Add(this->lblTimeIn);
			this->infoCard->Location = System::Drawing::Point(21, 239);
			this->infoCard->Margin = System::Windows::Forms::Padding(3, 2, 3, 2);
			this->infoCard->Name = L"infoCard";
			this->infoCard->Size = System::Drawing::Size(386, 138);
			this->infoCard->TabIndex = 2;
			this->infoCard->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &FormResult::infoCard_Paint);
			// 
			// lblCalcDetail
			// 
			this->lblCalcDetail->AutoSize = true;
			this->lblCalcDetail->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			this->lblCalcDetail->ForeColor = System::Drawing::Color::Gray;
			this->lblCalcDetail->Location = System::Drawing::Point(17, 111);
			this->lblCalcDetail->Name = L"lblCalcDetail";
			this->lblCalcDetail->Size = System::Drawing::Size(92, 20);
			this->lblCalcDetail->TabIndex = 0;
			this->lblCalcDetail->Text = L"Calculation...";
			// 
			// lblDuration
			// 
			this->lblDuration->AutoSize = true;
			this->lblDuration->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 14));
			this->lblDuration->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)), static_cast<System::Int32>(static_cast<System::Byte>(149)),
				static_cast<System::Int32>(static_cast<System::Byte>(237)));
			this->lblDuration->Location = System::Drawing::Point(17, 80);
			this->lblDuration->Name = L"lblDuration";
			this->lblDuration->Size = System::Drawing::Size(93, 25);
			this->lblDuration->TabIndex = 1;
			this->lblDuration->Text = L"Duration:";
			// 
			// lineSeparator
			// 
			this->lineSeparator->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lineSeparator->ForeColor = System::Drawing::Color::DimGray;
			this->lineSeparator->Location = System::Drawing::Point(17, 69);
			this->lineSeparator->Name = L"lineSeparator";
			this->lineSeparator->Size = System::Drawing::Size(351, 2);
			this->lineSeparator->TabIndex = 2;
			// 
			// lblTimeOut
			// 
			this->lblTimeOut->AutoSize = true;
			this->lblTimeOut->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->lblTimeOut->ForeColor = System::Drawing::Color::Silver;
			this->lblTimeOut->Location = System::Drawing::Point(17, 38);
			this->lblTimeOut->Name = L"lblTimeOut";
			this->lblTimeOut->Size = System::Drawing::Size(75, 21);
			this->lblTimeOut->TabIndex = 3;
			this->lblTimeOut->Text = L"Exit Time:";
			// 
			// lblTimeIn
			// 
			this->lblTimeIn->AutoSize = true;
			this->lblTimeIn->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->lblTimeIn->ForeColor = System::Drawing::Color::Silver;
			this->lblTimeIn->Location = System::Drawing::Point(17, 15);
			this->lblTimeIn->Name = L"lblTimeIn";
			this->lblTimeIn->Size = System::Drawing::Size(87, 21);
			this->lblTimeIn->TabIndex = 4;
			this->lblTimeIn->Text = L"Entry Time:";
			// 
			// priceCard
			// 
			this->priceCard->BackColor = System::Drawing::Color::Transparent;
			this->priceCard->Controls->Add(this->lblTotalFeeValue);
			this->priceCard->Location = System::Drawing::Point(21, 405);
			this->priceCard->Margin = System::Windows::Forms::Padding(3, 2, 3, 2);
			this->priceCard->Name = L"priceCard";
			this->priceCard->Size = System::Drawing::Size(386, 107);
			this->priceCard->TabIndex = 1;
			// 
			// lblUnit
			// 
			this->lblUnit->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->lblUnit->ForeColor = System::Drawing::Color::Gray;
			this->lblUnit->Location = System::Drawing::Point(21, 534);
			this->lblUnit->Name = L"lblUnit";
			this->lblUnit->Size = System::Drawing::Size(386, 40);
			this->lblUnit->TabIndex = 0;
			this->lblUnit->Text = L"THB";
			this->lblUnit->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->lblUnit->Click += gcnew System::EventHandler(this, &FormResult::lblUnit_Click);
			// 
			// lblTotalFeeValue
			// 
			this->lblTotalFeeValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 56, System::Drawing::FontStyle::Bold));
			this->lblTotalFeeValue->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(50)), static_cast<System::Int32>(static_cast<System::Byte>(205)),
				static_cast<System::Int32>(static_cast<System::Byte>(50)));
			this->lblTotalFeeValue->Location = System::Drawing::Point(0, 18);
			this->lblTotalFeeValue->Name = L"lblTotalFeeValue";
			this->lblTotalFeeValue->Size = System::Drawing::Size(386, 89);
			this->lblTotalFeeValue->TabIndex = 1;
			this->lblTotalFeeValue->Text = L"0";
			this->lblTotalFeeValue->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->lblTotalFeeValue->Click += gcnew System::EventHandler(this, &FormResult::lblTotalFeeValue_Click);
			// 
			// lblTotalFeeHeader
			// 
			this->lblTotalFeeHeader->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->lblTotalFeeHeader->ForeColor = System::Drawing::Color::Gray;
			this->lblTotalFeeHeader->Location = System::Drawing::Point(21, 395);
			this->lblTotalFeeHeader->Name = L"lblTotalFeeHeader";
			this->lblTotalFeeHeader->Size = System::Drawing::Size(386, 18);
			this->lblTotalFeeHeader->TabIndex = 2;
			this->lblTotalFeeHeader->Text = L"TOTAL AMOUNT";
			this->lblTotalFeeHeader->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// btnConfirm
			// 
			this->btnConfirm->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(0)), static_cast<System::Int32>(static_cast<System::Byte>(120)),
				static_cast<System::Int32>(static_cast<System::Byte>(215)));
			this->btnConfirm->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnConfirm->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->btnConfirm->FlatAppearance->BorderSize = 0;
			this->btnConfirm->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnConfirm->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold));
			this->btnConfirm->ForeColor = System::Drawing::Color::White;
			this->btnConfirm->Location = System::Drawing::Point(0, 589);
			this->btnConfirm->Margin = System::Windows::Forms::Padding(3, 2, 3, 2);
			this->btnConfirm->Name = L"btnConfirm";
			this->btnConfirm->Size = System::Drawing::Size(429, 61);
			this->btnConfirm->TabIndex = 0;
			this->btnConfirm->Text = L"CONFIRM PAYMENT";
			this->btnConfirm->UseVisualStyleBackColor = false;
			this->btnConfirm->Click += gcnew System::EventHandler(this, &FormResult::BtnBack_Click);
			// 
			// FormResult
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(28)),
				static_cast<System::Int32>(static_cast<System::Byte>(28)));
			this->ClientSize = System::Drawing::Size(429, 650);
			this->Controls->Add(this->lblUnit);
			this->Controls->Add(this->lblTotalFeeHeader);
			this->Controls->Add(this->btnConfirm);
			this->Controls->Add(this->priceCard);
			this->Controls->Add(this->infoCard);
			this->Controls->Add(this->lblProvince);
			this->Controls->Add(this->lblPlateValue);
			this->Controls->Add(this->pbPlateImage);
			this->Controls->Add(this->headerPanel);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			this->Margin = System::Windows::Forms::Padding(3, 2, 3, 2);
			this->Name = L"FormResult";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Parking Receipt";
			this->Load += gcnew System::EventHandler(this, &FormResult::FormResult_Load);
			this->headerPanel->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbPlateImage))->EndInit();
			this->infoCard->ResumeLayout(false);
			this->infoCard->PerformLayout();
			this->priceCard->ResumeLayout(false);
			this->ResumeLayout(false);

		}
#pragma endregion

		void FormResult_Load(Object^ sender, EventArgs^ e) {
			lblPlateValue->Text = plateNumber;

			if (String::IsNullOrWhiteSpace(provinceName)) {
				lblProvince->Text = L"---";
			}
			else {
				lblProvince->Text = provinceName;
			}

			TimeSpan duration = timeOut - timeIn;
			int chargeableMinutes = (int)Math::Ceiling(duration.TotalMinutes);
			int fee = chargeableMinutes * 5;

			lblTimeIn->Text = String::Format("Entry:   {0}", timeIn.ToString("HH:mm:ss"));
			lblTimeOut->Text = String::Format("Exit:    {0}", timeOut.ToString("HH:mm:ss"));

			String^ durText = "";
			if (duration.Hours > 0) durText += duration.Hours + " hr ";
			durText += duration.Minutes + " min " + duration.Seconds + " sec";
			lblDuration->Text = L"Duration:  " + durText;

			lblCalcDetail->Text = String::Format("Rate: {0} mins x 5 THB", chargeableMinutes);
			lblTotalFeeValue->Text = fee.ToString("N0");
		}

		void BtnBack_Click(Object^ sender, EventArgs^ e) {
			try {
				if (thankPlayer != nullptr) thankPlayer->Play();
				else SystemSounds::Beep->Play();
			}
			catch (...) {}

			this->btnConfirm->BackColor = System::Drawing::Color::SeaGreen;
			this->btnConfirm->Text = L"SUCCESS";
			this->Refresh();
			System::Threading::Thread::Sleep(600);
			this->Close();
		}
	private: System::Void lblTotalFeeValue_Click(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void infoCard_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
}
private: System::Void lblUnit_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void lblPlateValue_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void lblProvince_Click(System::Object^ sender, System::EventArgs^ e) {
}
};
}