#pragma once
#include "Dane.h"

namespace BazaMySQL {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;
	using namespace BazaMySQL;

	/// <summary>
	/// Ekran CRUD dla tabeli category (ten sam wzorzec co FormAktorzy)
	/// </summary>
	public ref class FormKategorie : public System::Windows::Forms::Form
	{
	public:
		FormKategorie(void)
		{
			InitializeComponent();
		}

	protected:
		/// <summary>
		/// Wyczyść wszystkie używane zasoby.
		/// </summary>
		~FormKategorie()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblSzukaj;
	private: System::Windows::Forms::TextBox^ txtSzukaj;
	private: System::Windows::Forms::Button^ btnOdswiez;
	private: System::Windows::Forms::DataGridView^ grdKategorie;
	private: System::Windows::Forms::GroupBox^ grpDaneKategorii;
	private: System::Windows::Forms::Label^ lblNazwa;
	private: System::Windows::Forms::TextBox^ txtNazwa;
	private: System::Windows::Forms::Button^ btnWyczysc;
	private: System::Windows::Forms::Button^ btnDodaj;
	private: System::Windows::Forms::Button^ btnZapisz;
	private: System::Windows::Forms::Button^ btnUsun;
	private: System::Windows::Forms::StatusStrip^ statusStrip1;
	private: System::Windows::Forms::ToolStripStatusLabel^ lblStatus;

	private:
		/// <summary>
		/// Wymagana zmienna projektanta.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Metoda wymagana do obsługi projektanta — nie należy modyfikować
		/// jej zawartości w edytorze kodu.
		/// </summary>
		void InitializeComponent(void)
		{
			this->lblSzukaj = (gcnew System::Windows::Forms::Label());
			this->txtSzukaj = (gcnew System::Windows::Forms::TextBox());
			this->btnOdswiez = (gcnew System::Windows::Forms::Button());
			this->grdKategorie = (gcnew System::Windows::Forms::DataGridView());
			this->grpDaneKategorii = (gcnew System::Windows::Forms::GroupBox());
			this->btnUsun = (gcnew System::Windows::Forms::Button());
			this->btnZapisz = (gcnew System::Windows::Forms::Button());
			this->btnDodaj = (gcnew System::Windows::Forms::Button());
			this->btnWyczysc = (gcnew System::Windows::Forms::Button());
			this->txtNazwa = (gcnew System::Windows::Forms::TextBox());
			this->lblNazwa = (gcnew System::Windows::Forms::Label());
			this->statusStrip1 = (gcnew System::Windows::Forms::StatusStrip());
			this->lblStatus = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->grdKategorie))->BeginInit();
			this->grpDaneKategorii->SuspendLayout();
			this->statusStrip1->SuspendLayout();
			this->SuspendLayout();
			//
			// lblSzukaj
			//
			this->lblSzukaj->AutoSize = true;
			this->lblSzukaj->Location = System::Drawing::Point(12, 15);
			this->lblSzukaj->Name = L"lblSzukaj";
			this->lblSzukaj->Size = System::Drawing::Size(44, 13);
			this->lblSzukaj->TabIndex = 0;
			this->lblSzukaj->Text = L"Szukaj:";
			//
			// txtSzukaj
			//
			this->txtSzukaj->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->txtSzukaj->Location = System::Drawing::Point(62, 12);
			this->txtSzukaj->Name = L"txtSzukaj";
			this->txtSzukaj->Size = System::Drawing::Size(414, 20);
			this->txtSzukaj->TabIndex = 1;
			this->txtSzukaj->TextChanged += gcnew System::EventHandler(this, &FormKategorie::txtSzukaj_TextChanged);
			//
			// btnOdswiez
			//
			this->btnOdswiez->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnOdswiez->Location = System::Drawing::Point(482, 10);
			this->btnOdswiez->Name = L"btnOdswiez";
			this->btnOdswiez->Size = System::Drawing::Size(90, 23);
			this->btnOdswiez->TabIndex = 2;
			this->btnOdswiez->Text = L"Odśwież";
			this->btnOdswiez->UseVisualStyleBackColor = true;
			this->btnOdswiez->Click += gcnew System::EventHandler(this, &FormKategorie::btnOdswiez_Click);
			//
			// grdKategorie
			//
			this->grdKategorie->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->grdKategorie->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->grdKategorie->Location = System::Drawing::Point(12, 38);
			this->grdKategorie->Name = L"grdKategorie";
			this->grdKategorie->Size = System::Drawing::Size(560, 268);
			this->grdKategorie->TabIndex = 3;
			this->grdKategorie->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &FormKategorie::grdKategorie_CellClick);
			this->grdKategorie->SelectionChanged += gcnew System::EventHandler(this, &FormKategorie::grdKategorie_SelectionChanged);
			//
			// grpDaneKategorii
			//
			this->grpDaneKategorii->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->grpDaneKategorii->Controls->Add(this->btnUsun);
			this->grpDaneKategorii->Controls->Add(this->btnZapisz);
			this->grpDaneKategorii->Controls->Add(this->btnDodaj);
			this->grpDaneKategorii->Controls->Add(this->btnWyczysc);
			this->grpDaneKategorii->Controls->Add(this->txtNazwa);
			this->grpDaneKategorii->Controls->Add(this->lblNazwa);
			this->grpDaneKategorii->Location = System::Drawing::Point(12, 312);
			this->grpDaneKategorii->Name = L"grpDaneKategorii";
			this->grpDaneKategorii->Size = System::Drawing::Size(560, 96);
			this->grpDaneKategorii->TabIndex = 4;
			this->grpDaneKategorii->TabStop = false;
			this->grpDaneKategorii->Text = L"Dane kategorii";
			//
			// btnUsun
			//
			this->btnUsun->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnUsun->Location = System::Drawing::Point(462, 58);
			this->btnUsun->Name = L"btnUsun";
			this->btnUsun->Size = System::Drawing::Size(90, 23);
			this->btnUsun->TabIndex = 5;
			this->btnUsun->Text = L"Usuń";
			this->btnUsun->UseVisualStyleBackColor = true;
			this->btnUsun->Click += gcnew System::EventHandler(this, &FormKategorie::btnUsun_Click);
			//
			// btnZapisz
			//
			this->btnZapisz->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnZapisz->Location = System::Drawing::Point(346, 58);
			this->btnZapisz->Name = L"btnZapisz";
			this->btnZapisz->Size = System::Drawing::Size(110, 23);
			this->btnZapisz->TabIndex = 4;
			this->btnZapisz->Text = L"Zapisz zmiany";
			this->btnZapisz->UseVisualStyleBackColor = true;
			this->btnZapisz->Click += gcnew System::EventHandler(this, &FormKategorie::btnZapisz_Click);
			//
			// btnDodaj
			//
			this->btnDodaj->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnDodaj->Location = System::Drawing::Point(250, 58);
			this->btnDodaj->Name = L"btnDodaj";
			this->btnDodaj->Size = System::Drawing::Size(90, 23);
			this->btnDodaj->TabIndex = 3;
			this->btnDodaj->Text = L"Dodaj";
			this->btnDodaj->UseVisualStyleBackColor = true;
			this->btnDodaj->Click += gcnew System::EventHandler(this, &FormKategorie::btnDodaj_Click);
			//
			// btnWyczysc
			//
			this->btnWyczysc->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnWyczysc->Location = System::Drawing::Point(462, 20);
			this->btnWyczysc->Name = L"btnWyczysc";
			this->btnWyczysc->Size = System::Drawing::Size(90, 23);
			this->btnWyczysc->TabIndex = 2;
			this->btnWyczysc->Text = L"Wyczyść";
			this->btnWyczysc->UseVisualStyleBackColor = true;
			this->btnWyczysc->Click += gcnew System::EventHandler(this, &FormKategorie::btnWyczysc_Click);
			//
			// txtNazwa
			//
			this->txtNazwa->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->txtNazwa->Location = System::Drawing::Point(58, 22);
			this->txtNazwa->MaxLength = 25;
			this->txtNazwa->Name = L"txtNazwa";
			this->txtNazwa->Size = System::Drawing::Size(398, 20);
			this->txtNazwa->TabIndex = 1;
			//
			// lblNazwa
			//
			this->lblNazwa->AutoSize = true;
			this->lblNazwa->Location = System::Drawing::Point(12, 25);
			this->lblNazwa->Name = L"lblNazwa";
			this->lblNazwa->Size = System::Drawing::Size(40, 13);
			this->lblNazwa->TabIndex = 0;
			this->lblNazwa->Text = L"Nazwa:";
			//
			// statusStrip1
			//
			this->statusStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->lblStatus });
			this->statusStrip1->Location = System::Drawing::Point(0, 419);
			this->statusStrip1->Name = L"statusStrip1";
			this->statusStrip1->Size = System::Drawing::Size(584, 22);
			this->statusStrip1->TabIndex = 5;
			this->statusStrip1->Text = L"statusStrip1";
			//
			// lblStatus
			//
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->Size = System::Drawing::Size(44, 17);
			this->lblStatus->Text = L"Gotowe";
			//
			// FormKategorie
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(584, 441);
			this->Controls->Add(this->statusStrip1);
			this->Controls->Add(this->grpDaneKategorii);
			this->Controls->Add(this->grdKategorie);
			this->Controls->Add(this->btnOdswiez);
			this->Controls->Add(this->txtSzukaj);
			this->Controls->Add(this->lblSzukaj);
			this->MinimizeBox = false;
			this->MinimumSize = System::Drawing::Size(480, 380);
			this->Name = L"FormKategorie";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Kategorie (sakila)";
			this->Load += gcnew System::EventHandler(this, &FormKategorie::FormKategorie_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->grdKategorie))->EndInit();
			this->grpDaneKategorii->ResumeLayout(false);
			this->grpDaneKategorii->PerformLayout();
			this->statusStrip1->ResumeLayout(false);
			this->statusStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private:
		int WybraneId() {
			if (grdKategorie->CurrentRow == nullptr) { return -1; }
			return Convert::ToInt32(grdKategorie->CurrentRow->Cells[L"Id"]->Value);
		}

		void ZaznaczWiersz(int id) {
			for each (DataGridViewRow^ wiersz in grdKategorie->Rows) {
				if (Convert::ToInt32(wiersz->Cells[L"Id"]->Value) == id) {
					grdKategorie->CurrentCell = wiersz->Cells[1];
					grdKategorie_SelectionChanged(grdKategorie, EventArgs::Empty);   // jak w FormAktorzy
					return;
				}
			}
		}

		void Odswiez(int idDoZaznaczenia) {
			try {
				grdKategorie->DataSource = KategoriaRepozytorium::Pobierz(txtSzukaj->Text->Trim());
				if (grdKategorie->Columns->Count > 0) {
					grdKategorie->Columns[L"Id"]->FillWeight = 30;
					grdKategorie->Columns[L"Zmieniono"]->DefaultCellStyle->Format = L"yyyy-MM-dd HH:mm:ss";
				}
				lblStatus->Text = String::Format(L"Liczba kategorii: {0}", grdKategorie->Rows->Count);
				if (idDoZaznaczenia > 0) { ZaznaczWiersz(idDoZaznaczenia); }
				if (grdKategorie->CurrentRow == nullptr) { txtNazwa->Clear(); }
			}
			catch (Exception^ ex) {
				PokazBlad(ex);
			}
		}

		void PokazBlad(Exception^ ex) {
			String^ tresc = ex->Message;
			MySqlException^ blad = dynamic_cast<MySqlException^>(ex);
			if (blad != nullptr) {
				if (blad->Number == 1451) {
					tresc = L"Nie można usunąć kategorii, bo są do niej przypisane filmy.";
				}
				else if (blad->Number == 1045) {
					tresc = L"Odmowa dostępu: sprawdź użytkownika i hasło do bazy.";
				}
			}
			MessageBox::Show(tresc, L"Błąd", MessageBoxButtons::OK, MessageBoxIcon::Error);
			lblStatus->Text = L"Operacja nie powiodła się";
		}

		bool DaneSaPoprawne() {
			if (String::IsNullOrWhiteSpace(txtNazwa->Text)) {
				MessageBox::Show(L"Podaj nazwę kategorii.", L"Brak danych",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		void WyczyscPole() {
			txtNazwa->Clear();
			txtNazwa->Focus();
		}

	private: System::Void FormKategorie_Load(System::Object^ sender, System::EventArgs^ e) {
		grdKategorie->ReadOnly = true;
		grdKategorie->AllowUserToAddRows = false;
		grdKategorie->AllowUserToDeleteRows = false;
		grdKategorie->MultiSelect = false;
		grdKategorie->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
		grdKategorie->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
		Odswiez(-1);
	}

	private: System::Void txtSzukaj_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		Odswiez(-1);
	}

	private: System::Void btnOdswiez_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtSzukaj->Text->Length > 0) { txtSzukaj->Clear(); }  // wywoła TextChanged
		else { Odswiez(-1); }
	}

	private: System::Void grdKategorie_SelectionChanged(System::Object^ sender, System::EventArgs^ e) {
		if (grdKategorie->CurrentRow == nullptr) {
			txtNazwa->Clear();
			return;
		}
		txtNazwa->Text = Convert::ToString(grdKategorie->CurrentRow->Cells[L"Nazwa"]->Value);
	}

	private: System::Void grdKategorie_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		grdKategorie_SelectionChanged(sender, e);
	}

	private: System::Void btnWyczysc_Click(System::Object^ sender, System::EventArgs^ e) {
		WyczyscPole();
	}

	private: System::Void btnDodaj_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!DaneSaPoprawne()) { return; }
		try {
			int noweId = KategoriaRepozytorium::Dodaj(txtNazwa->Text->Trim());
			Odswiez(noweId);
			WyczyscPole();
			lblStatus->Text = String::Format(L"Dodano kategorię (id = {0})", noweId);
		}
		catch (Exception^ ex) {
			PokazBlad(ex);
		}
	}

	private: System::Void btnZapisz_Click(System::Object^ sender, System::EventArgs^ e) {
		int id = WybraneId();
		if (id < 0) {
			MessageBox::Show(L"Najpierw wybierz kategorię z listy.");
			return;
		}
		if (!DaneSaPoprawne()) { return; }
		try {
			KategoriaRepozytorium::Zmien(id, txtNazwa->Text->Trim());
			Odswiez(id);
			lblStatus->Text = String::Format(L"Zapisano zmiany (id = {0})", id);
		}
		catch (Exception^ ex) {
			PokazBlad(ex);
		}
	}

	private: System::Void btnUsun_Click(System::Object^ sender, System::EventArgs^ e) {
		int id = WybraneId();
		if (id < 0) {
			MessageBox::Show(L"Najpierw wybierz kategorię z listy.");
			return;
		}
		String^ pytanie = String::Format(L"Czy na pewno usunąć kategorię: {0}?", txtNazwa->Text);
		if (MessageBox::Show(pytanie, L"Potwierdzenie", MessageBoxButtons::YesNo,
			MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		try {
			KategoriaRepozytorium::Usun(id);
			Odswiez(-1);
			lblStatus->Text = String::Format(L"Usunięto kategorię (id = {0})", id);
		}
		catch (Exception^ ex) {
			PokazBlad(ex);
		}
	}
	};
}
