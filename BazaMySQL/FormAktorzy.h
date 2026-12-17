#pragma once
#include "Dane.h"
#include "FormKategorie.h"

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
	/// Podsumowanie informacji o FormAktorzy
	/// </summary>
	public ref class FormAktorzy : public System::Windows::Forms::Form
	{
	public:
		FormAktorzy(void)
		{
			InitializeComponent();
			stronaBiezaca = 0;
			liczbaStron = 1;
			formularzGotowy = false;
			filmyBiezaceId = 0;
			filmyOczekujaceId = 0;
			filmyCzekaja = false;
			zmianaTrybuWToku = false;
		}

	protected:
		/// <summary>
		/// Wyczyść wszystkie używane zasoby.
		/// </summary>
		~FormAktorzy()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblSzukaj;
	private: System::Windows::Forms::TextBox^ txtSzukaj;
	private: System::Windows::Forms::Button^ btnOdswiez;
	private: System::Windows::Forms::Button^ btnEksport;
	private: System::Windows::Forms::Button^ btnKategorie;
	private: System::Windows::Forms::SplitContainer^ splAktorzyFilmy;
	private: System::Windows::Forms::DataGridView^ grdAktorzy;
	private: System::Windows::Forms::GroupBox^ grpFilmy;
	private: System::Windows::Forms::DataGridView^ grdFilmy;
	private: System::Windows::Forms::Button^ btnPoprzednia;
	private: System::Windows::Forms::Button^ btnNastepna;
	private: System::Windows::Forms::Label^ lblStrona;
	private: System::Windows::Forms::Label^ lblNaStrone;
	private: System::Windows::Forms::ComboBox^ cmbNaStrone;
	private: System::Windows::Forms::CheckBox^ chkEdycjaSiatki;
	private: System::Windows::Forms::Button^ btnZapiszSiatke;
	private: System::Windows::Forms::GroupBox^ grpDaneAktora;
	private: System::Windows::Forms::Label^ lblImie;
	private: System::Windows::Forms::TextBox^ txtImie;
	private: System::Windows::Forms::Label^ lblNazwisko;
	private: System::Windows::Forms::TextBox^ txtNazwisko;
	private: System::Windows::Forms::Button^ btnDodaj;
	private: System::Windows::Forms::Button^ btnZapisz;
	private: System::Windows::Forms::Button^ btnUsun;
	private: System::Windows::Forms::Button^ btnWyczysc;
	private: System::Windows::Forms::StatusStrip^ statusStrip1;
	private: System::Windows::Forms::ToolStripStatusLabel^ lblStatus;
	private: System::Windows::Forms::Timer^ tmrSzukaj;
	private: System::ComponentModel::BackgroundWorker^ bwOdswiez;
	private: System::ComponentModel::BackgroundWorker^ bwFilmy;

	private:
		/// <summary>
		/// Wymagana zmienna projektanta.
		/// </summary>
		System::ComponentModel::Container ^components;

		// stan listy aktorów
		int stronaBiezaca;       // numer strony od 0
		int liczbaStron;
		bool formularzGotowy;    // false do końca FormAktorzy_Load

		// odczyt w wątku roboczym: żądanie, które się wykonuje, i to, które czeka na swoją kolej
		ParametryListy^ biezace;
		bool biezaceWyczysc;
		String^ biezacyKomunikat;
		ParametryListy^ oczekujace;
		bool oczekujaceWyczysc;
		String^ oczekujacyKomunikat;

		// filmy aktora wczytywane w drugim wątku roboczym
		int filmyBiezaceId;
		int filmyOczekujaceId;
		bool filmyCzekaja;

		bool zmianaTrybuWToku;   // blokada ponownego wejścia w chkEdycjaSiatki_CheckedChanged

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Metoda wymagana do obsługi projektanta — nie należy modyfikować
		/// jej zawartości w edytorze kodu.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->lblSzukaj = (gcnew System::Windows::Forms::Label());
			this->txtSzukaj = (gcnew System::Windows::Forms::TextBox());
			this->btnOdswiez = (gcnew System::Windows::Forms::Button());
			this->btnEksport = (gcnew System::Windows::Forms::Button());
			this->btnKategorie = (gcnew System::Windows::Forms::Button());
			this->splAktorzyFilmy = (gcnew System::Windows::Forms::SplitContainer());
			this->grdAktorzy = (gcnew System::Windows::Forms::DataGridView());
			this->grpFilmy = (gcnew System::Windows::Forms::GroupBox());
			this->grdFilmy = (gcnew System::Windows::Forms::DataGridView());
			this->btnPoprzednia = (gcnew System::Windows::Forms::Button());
			this->btnNastepna = (gcnew System::Windows::Forms::Button());
			this->lblStrona = (gcnew System::Windows::Forms::Label());
			this->lblNaStrone = (gcnew System::Windows::Forms::Label());
			this->cmbNaStrone = (gcnew System::Windows::Forms::ComboBox());
			this->chkEdycjaSiatki = (gcnew System::Windows::Forms::CheckBox());
			this->btnZapiszSiatke = (gcnew System::Windows::Forms::Button());
			this->grpDaneAktora = (gcnew System::Windows::Forms::GroupBox());
			this->lblImie = (gcnew System::Windows::Forms::Label());
			this->txtImie = (gcnew System::Windows::Forms::TextBox());
			this->lblNazwisko = (gcnew System::Windows::Forms::Label());
			this->txtNazwisko = (gcnew System::Windows::Forms::TextBox());
			this->btnDodaj = (gcnew System::Windows::Forms::Button());
			this->btnZapisz = (gcnew System::Windows::Forms::Button());
			this->btnUsun = (gcnew System::Windows::Forms::Button());
			this->btnWyczysc = (gcnew System::Windows::Forms::Button());
			this->statusStrip1 = (gcnew System::Windows::Forms::StatusStrip());
			this->lblStatus = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			this->tmrSzukaj = (gcnew System::Windows::Forms::Timer(this->components));
			this->bwOdswiez = (gcnew System::ComponentModel::BackgroundWorker());
			this->bwFilmy = (gcnew System::ComponentModel::BackgroundWorker());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splAktorzyFilmy))->BeginInit();
			this->splAktorzyFilmy->Panel1->SuspendLayout();
			this->splAktorzyFilmy->Panel2->SuspendLayout();
			this->splAktorzyFilmy->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->grdAktorzy))->BeginInit();
			this->grpFilmy->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->grdFilmy))->BeginInit();
			this->grpDaneAktora->SuspendLayout();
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
			this->txtSzukaj->Size = System::Drawing::Size(522, 20);
			this->txtSzukaj->TabIndex = 1;
			this->txtSzukaj->TextChanged += gcnew System::EventHandler(this, &FormAktorzy::txtSzukaj_TextChanged);
			// 
			// btnOdswiez
			// 
			this->btnOdswiez->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnOdswiez->Location = System::Drawing::Point(590, 10);
			this->btnOdswiez->Name = L"btnOdswiez";
			this->btnOdswiez->Size = System::Drawing::Size(90, 23);
			this->btnOdswiez->TabIndex = 2;
			this->btnOdswiez->Text = L"Odśwież";
			this->btnOdswiez->UseVisualStyleBackColor = true;
			this->btnOdswiez->Click += gcnew System::EventHandler(this, &FormAktorzy::btnOdswiez_Click);
			// 
			// btnEksport
			// 
			this->btnEksport->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnEksport->Location = System::Drawing::Point(686, 10);
			this->btnEksport->Name = L"btnEksport";
			this->btnEksport->Size = System::Drawing::Size(90, 23);
			this->btnEksport->TabIndex = 3;
			this->btnEksport->Text = L"Eksport CSV…";
			this->btnEksport->UseVisualStyleBackColor = true;
			this->btnEksport->Click += gcnew System::EventHandler(this, &FormAktorzy::btnEksport_Click);
			// 
			// btnKategorie
			// 
			this->btnKategorie->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnKategorie->Location = System::Drawing::Point(782, 10);
			this->btnKategorie->Name = L"btnKategorie";
			this->btnKategorie->Size = System::Drawing::Size(90, 23);
			this->btnKategorie->TabIndex = 4;
			this->btnKategorie->Text = L"Kategorie…";
			this->btnKategorie->UseVisualStyleBackColor = true;
			this->btnKategorie->Click += gcnew System::EventHandler(this, &FormAktorzy::btnKategorie_Click);
			// 
			// splAktorzyFilmy
			// 
			this->splAktorzyFilmy->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->splAktorzyFilmy->FixedPanel = System::Windows::Forms::FixedPanel::Panel2;
			this->splAktorzyFilmy->Location = System::Drawing::Point(12, 38);
			this->splAktorzyFilmy->Name = L"splAktorzyFilmy";
			// 
			// splAktorzyFilmy.Panel1
			// 
			this->splAktorzyFilmy->Panel1->Controls->Add(this->grdAktorzy);
			// 
			// splAktorzyFilmy.Panel2
			// 
			this->splAktorzyFilmy->Panel2->Controls->Add(this->grpFilmy);
			this->splAktorzyFilmy->Size = System::Drawing::Size(860, 366);
			this->splAktorzyFilmy->SplitterDistance = 560;
			this->splAktorzyFilmy->TabIndex = 5;
			// 
			// grdAktorzy
			// 
			this->grdAktorzy->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->grdAktorzy->Dock = System::Windows::Forms::DockStyle::Fill;
			this->grdAktorzy->Location = System::Drawing::Point(0, 0);
			this->grdAktorzy->Name = L"grdAktorzy";
			this->grdAktorzy->Size = System::Drawing::Size(560, 366);
			this->grdAktorzy->TabIndex = 0;
			this->grdAktorzy->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &FormAktorzy::grdAktorzy_CellClick);
			this->grdAktorzy->CellEndEdit += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &FormAktorzy::grdAktorzy_CellEndEdit);
			this->grdAktorzy->CellValidating += gcnew System::Windows::Forms::DataGridViewCellValidatingEventHandler(this, &FormAktorzy::grdAktorzy_CellValidating);
			this->grdAktorzy->SelectionChanged += gcnew System::EventHandler(this, &FormAktorzy::grdAktorzy_SelectionChanged);
			// 
			// grpFilmy
			// 
			this->grpFilmy->Controls->Add(this->grdFilmy);
			this->grpFilmy->Dock = System::Windows::Forms::DockStyle::Fill;
			this->grpFilmy->Location = System::Drawing::Point(0, 0);
			this->grpFilmy->Name = L"grpFilmy";
			this->grpFilmy->Size = System::Drawing::Size(296, 366);
			this->grpFilmy->TabIndex = 0;
			this->grpFilmy->TabStop = false;
			this->grpFilmy->Text = L"Filmy aktora";
			// 
			// grdFilmy
			// 
			this->grdFilmy->AllowUserToAddRows = false;
			this->grdFilmy->AllowUserToDeleteRows = false;
			this->grdFilmy->AllowUserToResizeRows = false;
			this->grdFilmy->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->grdFilmy->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->grdFilmy->Dock = System::Windows::Forms::DockStyle::Fill;
			this->grdFilmy->Location = System::Drawing::Point(3, 16);
			this->grdFilmy->MultiSelect = false;
			this->grdFilmy->Name = L"grdFilmy";
			this->grdFilmy->ReadOnly = true;
			this->grdFilmy->RowHeadersVisible = false;
			this->grdFilmy->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->grdFilmy->Size = System::Drawing::Size(290, 347);
			this->grdFilmy->TabIndex = 0;
			// 
			// btnPoprzednia
			// 
			this->btnPoprzednia->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->btnPoprzednia->Enabled = false;
			this->btnPoprzednia->Location = System::Drawing::Point(12, 410);
			this->btnPoprzednia->Name = L"btnPoprzednia";
			this->btnPoprzednia->Size = System::Drawing::Size(100, 23);
			this->btnPoprzednia->TabIndex = 6;
			this->btnPoprzednia->Text = L"« Poprzednia";
			this->btnPoprzednia->UseVisualStyleBackColor = true;
			this->btnPoprzednia->Click += gcnew System::EventHandler(this, &FormAktorzy::btnPoprzednia_Click);
			// 
			// btnNastepna
			// 
			this->btnNastepna->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->btnNastepna->Enabled = false;
			this->btnNastepna->Location = System::Drawing::Point(118, 410);
			this->btnNastepna->Name = L"btnNastepna";
			this->btnNastepna->Size = System::Drawing::Size(100, 23);
			this->btnNastepna->TabIndex = 7;
			this->btnNastepna->Text = L"Następna »";
			this->btnNastepna->UseVisualStyleBackColor = true;
			this->btnNastepna->Click += gcnew System::EventHandler(this, &FormAktorzy::btnNastepna_Click);
			// 
			// lblStrona
			// 
			this->lblStrona->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->lblStrona->AutoSize = true;
			this->lblStrona->Location = System::Drawing::Point(226, 415);
			this->lblStrona->Name = L"lblStrona";
			this->lblStrona->Size = System::Drawing::Size(72, 13);
			this->lblStrona->TabIndex = 8;
			this->lblStrona->Text = L"Strona 1 z 1";
			// 
			// lblNaStrone
			// 
			this->lblNaStrone->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->lblNaStrone->AutoSize = true;
			this->lblNaStrone->Location = System::Drawing::Point(330, 415);
			this->lblNaStrone->Name = L"lblNaStrone";
			this->lblNaStrone->Size = System::Drawing::Size(57, 13);
			this->lblNaStrone->TabIndex = 9;
			this->lblNaStrone->Text = L"Na stronę:";
			// 
			// cmbNaStrone
			// 
			this->cmbNaStrone->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->cmbNaStrone->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbNaStrone->FormattingEnabled = true;
			this->cmbNaStrone->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"Wszystkie", L"25", L"50", L"100" });
			this->cmbNaStrone->Location = System::Drawing::Point(390, 411);
			this->cmbNaStrone->Name = L"cmbNaStrone";
			this->cmbNaStrone->Size = System::Drawing::Size(90, 21);
			this->cmbNaStrone->TabIndex = 10;
			this->cmbNaStrone->SelectedIndexChanged += gcnew System::EventHandler(this, &FormAktorzy::cmbNaStrone_SelectedIndexChanged);
			// 
			// chkEdycjaSiatki
			// 
			this->chkEdycjaSiatki->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right));
			this->chkEdycjaSiatki->AutoSize = true;
			this->chkEdycjaSiatki->Location = System::Drawing::Point(656, 414);
			this->chkEdycjaSiatki->Name = L"chkEdycjaSiatki";
			this->chkEdycjaSiatki->Size = System::Drawing::Size(100, 17);
			this->chkEdycjaSiatki->TabIndex = 11;
			this->chkEdycjaSiatki->Text = L"Edycja w siatce";
			this->chkEdycjaSiatki->UseVisualStyleBackColor = true;
			this->chkEdycjaSiatki->CheckedChanged += gcnew System::EventHandler(this, &FormAktorzy::chkEdycjaSiatki_CheckedChanged);
			// 
			// btnZapiszSiatke
			// 
			this->btnZapiszSiatke->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right));
			this->btnZapiszSiatke->Enabled = false;
			this->btnZapiszSiatke->Location = System::Drawing::Point(762, 410);
			this->btnZapiszSiatke->Name = L"btnZapiszSiatke";
			this->btnZapiszSiatke->Size = System::Drawing::Size(110, 23);
			this->btnZapiszSiatke->TabIndex = 12;
			this->btnZapiszSiatke->Text = L"Zapisz siatkę";
			this->btnZapiszSiatke->UseVisualStyleBackColor = true;
			this->btnZapiszSiatke->Click += gcnew System::EventHandler(this, &FormAktorzy::btnZapiszSiatke_Click);
			// 
			// grpDaneAktora
			// 
			this->grpDaneAktora->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->grpDaneAktora->Controls->Add(this->btnWyczysc);
			this->grpDaneAktora->Controls->Add(this->btnUsun);
			this->grpDaneAktora->Controls->Add(this->btnZapisz);
			this->grpDaneAktora->Controls->Add(this->btnDodaj);
			this->grpDaneAktora->Controls->Add(this->txtNazwisko);
			this->grpDaneAktora->Controls->Add(this->lblNazwisko);
			this->grpDaneAktora->Controls->Add(this->txtImie);
			this->grpDaneAktora->Controls->Add(this->lblImie);
			this->grpDaneAktora->Location = System::Drawing::Point(12, 439);
			this->grpDaneAktora->Name = L"grpDaneAktora";
			this->grpDaneAktora->Size = System::Drawing::Size(860, 92);
			this->grpDaneAktora->TabIndex = 13;
			this->grpDaneAktora->TabStop = false;
			this->grpDaneAktora->Text = L"Dane aktora";
			// 
			// btnWyczysc
			// 
			this->btnWyczysc->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnWyczysc->Location = System::Drawing::Point(762, 20);
			this->btnWyczysc->Name = L"btnWyczysc";
			this->btnWyczysc->Size = System::Drawing::Size(90, 23);
			this->btnWyczysc->TabIndex = 4;
			this->btnWyczysc->Text = L"Wyczyść";
			this->btnWyczysc->UseVisualStyleBackColor = true;
			this->btnWyczysc->Click += gcnew System::EventHandler(this, &FormAktorzy::btnWyczysc_Click);
			// 
			// btnUsun
			// 
			this->btnUsun->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnUsun->Location = System::Drawing::Point(762, 58);
			this->btnUsun->Name = L"btnUsun";
			this->btnUsun->Size = System::Drawing::Size(90, 23);
			this->btnUsun->TabIndex = 7;
			this->btnUsun->Text = L"Usuń";
			this->btnUsun->UseVisualStyleBackColor = true;
			this->btnUsun->Click += gcnew System::EventHandler(this, &FormAktorzy::btnUsun_Click);
			// 
			// btnZapisz
			// 
			this->btnZapisz->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnZapisz->Location = System::Drawing::Point(646, 58);
			this->btnZapisz->Name = L"btnZapisz";
			this->btnZapisz->Size = System::Drawing::Size(110, 23);
			this->btnZapisz->TabIndex = 6;
			this->btnZapisz->Text = L"Zapisz zmiany";
			this->btnZapisz->UseVisualStyleBackColor = true;
			this->btnZapisz->Click += gcnew System::EventHandler(this, &FormAktorzy::btnZapisz_Click);
			// 
			// btnDodaj
			// 
			this->btnDodaj->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnDodaj->Location = System::Drawing::Point(550, 58);
			this->btnDodaj->Name = L"btnDodaj";
			this->btnDodaj->Size = System::Drawing::Size(90, 23);
			this->btnDodaj->TabIndex = 5;
			this->btnDodaj->Text = L"Dodaj";
			this->btnDodaj->UseVisualStyleBackColor = true;
			this->btnDodaj->Click += gcnew System::EventHandler(this, &FormAktorzy::btnDodaj_Click);
			// 
			// txtNazwisko
			// 
			this->txtNazwisko->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->txtNazwisko->Location = System::Drawing::Point(376, 22);
			this->txtNazwisko->MaxLength = 45;
			this->txtNazwisko->Name = L"txtNazwisko";
			this->txtNazwisko->Size = System::Drawing::Size(380, 20);
			this->txtNazwisko->TabIndex = 3;
			// 
			// lblNazwisko
			// 
			this->lblNazwisko->AutoSize = true;
			this->lblNazwisko->Location = System::Drawing::Point(316, 25);
			this->lblNazwisko->Name = L"lblNazwisko";
			this->lblNazwisko->Size = System::Drawing::Size(56, 13);
			this->lblNazwisko->TabIndex = 2;
			this->lblNazwisko->Text = L"Nazwisko:";
			// 
			// txtImie
			// 
			this->txtImie->Location = System::Drawing::Point(48, 22);
			this->txtImie->MaxLength = 45;
			this->txtImie->Name = L"txtImie";
			this->txtImie->Size = System::Drawing::Size(250, 20);
			this->txtImie->TabIndex = 1;
			// 
			// lblImie
			// 
			this->lblImie->AutoSize = true;
			this->lblImie->Location = System::Drawing::Point(12, 25);
			this->lblImie->Name = L"lblImie";
			this->lblImie->Size = System::Drawing::Size(30, 13);
			this->lblImie->TabIndex = 0;
			this->lblImie->Text = L"Imię:";
			// 
			// statusStrip1
			// 
			this->statusStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->lblStatus });
			this->statusStrip1->Location = System::Drawing::Point(0, 539);
			this->statusStrip1->Name = L"statusStrip1";
			this->statusStrip1->Size = System::Drawing::Size(884, 22);
			this->statusStrip1->TabIndex = 14;
			this->statusStrip1->Text = L"statusStrip1";
			// 
			// lblStatus
			// 
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->Size = System::Drawing::Size(44, 17);
			this->lblStatus->Text = L"Gotowe";
			// 
			// tmrSzukaj
			// 
			this->tmrSzukaj->Interval = 300;
			this->tmrSzukaj->Tick += gcnew System::EventHandler(this, &FormAktorzy::tmrSzukaj_Tick);
			// 
			// bwOdswiez
			// 
			this->bwOdswiez->DoWork += gcnew System::ComponentModel::DoWorkEventHandler(this, &FormAktorzy::bwOdswiez_DoWork);
			this->bwOdswiez->RunWorkerCompleted += gcnew System::ComponentModel::RunWorkerCompletedEventHandler(this, &FormAktorzy::bwOdswiez_RunWorkerCompleted);
			// 
			// bwFilmy
			// 
			this->bwFilmy->DoWork += gcnew System::ComponentModel::DoWorkEventHandler(this, &FormAktorzy::bwFilmy_DoWork);
			this->bwFilmy->RunWorkerCompleted += gcnew System::ComponentModel::RunWorkerCompletedEventHandler(this, &FormAktorzy::bwFilmy_RunWorkerCompleted);
			// 
			// FormAktorzy
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(884, 561);
			this->Controls->Add(this->statusStrip1);
			this->Controls->Add(this->grpDaneAktora);
			this->Controls->Add(this->btnZapiszSiatke);
			this->Controls->Add(this->chkEdycjaSiatki);
			this->Controls->Add(this->cmbNaStrone);
			this->Controls->Add(this->lblNaStrone);
			this->Controls->Add(this->lblStrona);
			this->Controls->Add(this->btnNastepna);
			this->Controls->Add(this->btnPoprzednia);
			this->Controls->Add(this->splAktorzyFilmy);
			this->Controls->Add(this->btnKategorie);
			this->Controls->Add(this->btnEksport);
			this->Controls->Add(this->btnOdswiez);
			this->Controls->Add(this->txtSzukaj);
			this->Controls->Add(this->lblSzukaj);
			this->MinimumSize = System::Drawing::Size(780, 520);
			this->Name = L"FormAktorzy";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Aktorzy (sakila)";
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &FormAktorzy::FormAktorzy_FormClosing);
			this->Load += gcnew System::EventHandler(this, &FormAktorzy::FormAktorzy_Load);
			this->splAktorzyFilmy->Panel1->ResumeLayout(false);
			this->splAktorzyFilmy->Panel2->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splAktorzyFilmy))->EndInit();
			this->splAktorzyFilmy->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->grdAktorzy))->EndInit();
			this->grpFilmy->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->grdFilmy))->EndInit();
			this->grpDaneAktora->ResumeLayout(false);
			this->grpDaneAktora->PerformLayout();
			this->statusStrip1->ResumeLayout(false);
			this->statusStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private:
		int WybraneId() {
			if (grdAktorzy->CurrentRow == nullptr) { return -1; }
			return Convert::ToInt32(grdAktorzy->CurrentRow->Cells[L"Id"]->Value);
		}

		void ZaznaczWiersz(int id) {
			for each (DataGridViewRow^ wiersz in grdAktorzy->Rows) {
				if (Convert::ToInt32(wiersz->Cells[L"Id"]->Value) == id) {
					grdAktorzy->CurrentCell = wiersz->Cells[1];
					// SelectionChanged przy zmianie z kodu przychodzi, zanim zmieni się CurrentRow,
					// więc dane zaznaczonego wiersza wczytujemy do pól jeszcze raz
					grdAktorzy_SelectionChanged(grdAktorzy, EventArgs::Empty);
					return;
				}
			}
		}

		int NaStrone() {
			if (cmbNaStrone->SelectedIndex <= 0) { return 0; }   // "Wszystkie"
			return Convert::ToInt32(cmbNaStrone->SelectedItem);
		}

		void Odswiez(int idDoZaznaczenia) {
			Odswiez(idDoZaznaczenia, false, nullptr);
		}

		// Lista jest pobierana w wątku roboczym (BackgroundWorker), więc okno nie zamarza.
		// Czyszczenie pól i komunikat w pasku statusu stosujemy dopiero po wczytaniu nowej listy.
		void Odswiez(int idDoZaznaczenia, bool wyczyscPola, String^ komunikat) {
			if (!ZmianyWSiatceObsluzone()) { return; }
			ParametryListy^ parametry = gcnew ParametryListy();
			parametry->Fraza = txtSzukaj->Text->Trim();
			parametry->NaStrone = NaStrone();
			parametry->NumerStrony = stronaBiezaca;
			parametry->IdDoZaznaczenia = idDoZaznaczenia;
			if (oczekujace != nullptr) {   // poprzednie żądanie jeszcze czeka: przejmij jego ustawienia
				wyczyscPola = wyczyscPola || oczekujaceWyczysc;
				if (komunikat == nullptr) { komunikat = oczekujacyKomunikat; }
				if (idDoZaznaczenia <= 0) { parametry->IdDoZaznaczenia = oczekujace->IdDoZaznaczenia; }
			}
			oczekujace = parametry;
			oczekujaceWyczysc = wyczyscPola;
			oczekujacyKomunikat = komunikat;
			if (!bwOdswiez->IsBusy) { UruchomOdswiezanie(); }
		}

		void UruchomOdswiezanie() {
			biezace = oczekujace;
			biezaceWyczysc = oczekujaceWyczysc;
			biezacyKomunikat = oczekujacyKomunikat;
			oczekujace = nullptr;
			oczekujaceWyczysc = false;
			oczekujacyKomunikat = nullptr;
			lblStatus->Text = L"Wczytywanie danych…";
			this->UseWaitCursor = true;
			bwOdswiez->RunWorkerAsync(biezace);
		}

		void PokazListe(StronaListy^ wynik, int idDoZaznaczenia) {
			stronaBiezaca = wynik->NumerStrony;
			liczbaStron = wynik->LiczbaStron;
			grdAktorzy->DataSource = wynik->Tabela;
			UstawKolumnyAktorow();
			if (wynik->Stronicowanie) {
				lblStatus->Text = String::Format(L"Liczba rekordów: {0} (na tej stronie: {1})",
					wynik->Wszystkich, grdAktorzy->Rows->Count);
			}
			else {
				lblStatus->Text = String::Format(L"Liczba rekordów: {0}", grdAktorzy->Rows->Count);
			}
			lblStrona->Text = String::Format(L"Strona {0} z {1}", stronaBiezaca + 1, liczbaStron);
			btnPoprzednia->Enabled = stronaBiezaca > 0;
			btnNastepna->Enabled = stronaBiezaca < liczbaStron - 1;
			if (idDoZaznaczenia > 0) { ZaznaczWiersz(idDoZaznaczenia); }
			if (grdAktorzy->CurrentRow == nullptr) {
				txtImie->Clear();
				txtNazwisko->Clear();
				PokazFilmy(-1);
			}
		}

		void UstawKolumnyAktorow() {
			if (grdAktorzy->Columns->Count == 0) { return; }
			grdAktorzy->Columns[L"Id"]->FillWeight = 40;
			grdAktorzy->Columns[L"Imie"]->HeaderText = L"Imię";
			grdAktorzy->Columns[L"Zmieniono"]->DefaultCellStyle->Format = L"yyyy-MM-dd HH:mm:ss";
			if (!grdAktorzy->ReadOnly) {   // tryb edycji w siatce: zmieniamy tylko imię i nazwisko
				grdAktorzy->Columns[L"Id"]->ReadOnly = true;
				grdAktorzy->Columns[L"Zmieniono"]->ReadOnly = true;
			}
			DataGridViewTextBoxColumn^ kolumna = dynamic_cast<DataGridViewTextBoxColumn^>(grdAktorzy->Columns[L"Imie"]);
			if (kolumna != nullptr) { kolumna->MaxInputLength = 45; }
			kolumna = dynamic_cast<DataGridViewTextBoxColumn^>(grdAktorzy->Columns[L"Nazwisko"]);
			if (kolumna != nullptr) { kolumna->MaxInputLength = 45; }
		}

		// zatwierdza edytowaną komórkę i wiersz, żeby zmiana trafiła do DataTable
		bool ZatwierdzEdycjeSiatki() {
			if (!grdAktorzy->EndEdit()) { return false; }   // walidacja nie przepuściła (np. puste pole)
			if (grdAktorzy->DataSource != nullptr) {
				grdAktorzy->BindingContext[grdAktorzy->DataSource]->EndCurrentEdit();
			}
			return true;
		}

		bool ZapiszZmianyWSiatce(bool odswiezPoZapisie) {
			DataTable^ tabela = dynamic_cast<DataTable^>(grdAktorzy->DataSource);
			if (tabela == nullptr) { return true; }
			if (!ZatwierdzEdycjeSiatki()) { return false; }
			try {
				int zapisane = AktorRepozytorium::ZapiszSiatke(tabela);
				String^ komunikat = String::Format(L"Zapisano zmiany z siatki (wierszy: {0})", zapisane);
				if (odswiezPoZapisie) { Odswiez(WybraneId(), false, komunikat); }
				else { lblStatus->Text = komunikat; }
				return true;
			}
			catch (Exception^ ex) {
				PokazBlad(ex);
				return false;
			}
		}

		// pole CSV: daty w formacie ISO, cudzysłów wokół tekstu ze średnikiem, cudzysłowem lub końcem linii
		static String^ PoleCsv(Object^ wartosc) {
			String^ tekst;
			if (wartosc == nullptr || dynamic_cast<DBNull^>(wartosc) != nullptr) {
				tekst = String::Empty;
			}
			else if (wartosc->GetType() == DateTime::typeid) {
				tekst = safe_cast<DateTime>(wartosc).ToString(L"yyyy-MM-dd HH:mm:ss");
			}
			else {
				tekst = Convert::ToString(wartosc);
			}
			if (tekst->IndexOfAny(gcnew array<wchar_t>{ L';', L'"', L'\r', L'\n' }) >= 0) {
				tekst = L"\"" + tekst->Replace(L"\"", L"\"\"") + L"\"";
			}
			return tekst;
		}

		// zapis widocznej listy (kolumny i wiersze w kolejności z siatki), UTF-8 z BOM, separator ";"
		int ZapiszCsv(DataGridView^ siatka, String^ sciezka) {
			System::IO::StreamWriter plik(sciezka, false, gcnew System::Text::UTF8Encoding(true));
			System::Collections::Generic::List<String^>^ pola = gcnew System::Collections::Generic::List<String^>();
			for each (DataGridViewColumn^ kolumna in siatka->Columns) {
				if (kolumna->Visible) { pola->Add(PoleCsv(kolumna->HeaderText)); }
			}
			plik.WriteLine(String::Join(L";", pola->ToArray()));
			int wiersze = 0;
			for each (DataGridViewRow^ wiersz in siatka->Rows) {
				if (wiersz->IsNewRow) { continue; }
				pola->Clear();
				for each (DataGridViewColumn^ kolumna in siatka->Columns) {
					if (kolumna->Visible) { pola->Add(PoleCsv(wiersz->Cells[kolumna->Index]->Value)); }
				}
				plik.WriteLine(String::Join(L";", pola->ToArray()));
				wiersze++;
			}
			return wiersze;
		}

		// przed przeładowaniem listy lub zamknięciem okna: co zrobić z niezapisanymi zmianami w siatce
		bool ZmianyWSiatceObsluzone() {
			DataTable^ tabela = dynamic_cast<DataTable^>(grdAktorzy->DataSource);
			if (tabela == nullptr || grdAktorzy->ReadOnly) { return true; }
			if (!ZatwierdzEdycjeSiatki()) { return false; }
			if (tabela->GetChanges() == nullptr) { return true; }
			System::Windows::Forms::DialogResult odpowiedz = MessageBox::Show(
				L"W siatce są niezapisane zmiany. Zapisać je?", L"Niezapisane zmiany",
				MessageBoxButtons::YesNoCancel, MessageBoxIcon::Question);
			if (odpowiedz == System::Windows::Forms::DialogResult::Cancel) { return false; }
			if (odpowiedz == System::Windows::Forms::DialogResult::No) {
				tabela->RejectChanges();
				return true;
			}
			return ZapiszZmianyWSiatce(false);
		}

		void PokazBlad(Exception^ ex) {
			String^ tresc = ex->Message;
			MySqlException^ blad = dynamic_cast<MySqlException^>(ex);
			if (blad != nullptr) {
				if (blad->Number == 1451) {
					tresc = L"Nie można usunąć rekordu, bo są z nim powiązane inne dane (np. filmy).";
				}
				else if (blad->Number == 1045) {
					tresc = L"Odmowa dostępu: sprawdź użytkownika i hasło do bazy.";
				}
			}
			MessageBox::Show(tresc, L"Błąd", MessageBoxButtons::OK, MessageBoxIcon::Error);
			lblStatus->Text = L"Operacja nie powiodła się";
		}

		bool DaneSaPoprawne() {
			if (String::IsNullOrWhiteSpace(txtImie->Text) ||
				String::IsNullOrWhiteSpace(txtNazwisko->Text)) {
				MessageBox::Show(L"Podaj imię i nazwisko.", L"Brak danych",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		void WyczyscPola() {
			txtImie->Clear();
			txtNazwisko->Clear();
			txtImie->Focus();
		}

		// Filmy wybranego aktora w drugiej siatce (tylko odczyt), wczytywane w wątku roboczym
		void PokazFilmy(int idAktora) {
			if (!filmyCzekaja && idAktora == filmyBiezaceId) { return; }   // te filmy już są albo się wczytują
			filmyOczekujaceId = idAktora;
			filmyCzekaja = true;
			if (!bwFilmy->IsBusy) { UruchomFilmy(); }
		}

		void UruchomFilmy() {
			filmyCzekaja = false;
			filmyBiezaceId = filmyOczekujaceId;
			if (filmyBiezaceId <= 0) {
				grdFilmy->DataSource = nullptr;
				grpFilmy->Text = L"Filmy aktora";
				return;
			}
			grpFilmy->Text = L"Filmy aktora (wczytywanie…)";
			bwFilmy->RunWorkerAsync(filmyBiezaceId);
		}

		void UstawKolumnyFilmow() {
			if (grdFilmy->Columns->Count == 0) { return; }
			grdFilmy->Columns[L"Id"]->Visible = false;
			grdFilmy->Columns[L"Tytul"]->HeaderText = L"Tytuł";
			grdFilmy->Columns[L"Tytul"]->FillWeight = 200;
			grdFilmy->Columns[L"Rok"]->FillWeight = 50;
		}

	private: System::Void FormAktorzy_Load(System::Object^ sender, System::EventArgs^ e) {
		grdAktorzy->ReadOnly = true;
		grdAktorzy->AllowUserToAddRows = false;
		grdAktorzy->AllowUserToDeleteRows = false;
		grdAktorzy->MultiSelect = false;
		grdAktorzy->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
		grdAktorzy->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
		cmbNaStrone->SelectedIndex = 0;   // "Wszystkie"
		Odswiez(-1);
		formularzGotowy = true;
	}

	private: System::Void txtSzukaj_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		// zapytanie wysyłamy dopiero 300 ms po ostatnim naciśnięciu klawisza
		tmrSzukaj->Stop();
		tmrSzukaj->Start();
	}

	private: System::Void tmrSzukaj_Tick(System::Object^ sender, System::EventArgs^ e) {
		tmrSzukaj->Stop();
		stronaBiezaca = 0;
		Odswiez(-1);
	}

	private: System::Void grdAktorzy_SelectionChanged(System::Object^ sender, System::EventArgs^ e) {
		if (grdAktorzy->CurrentRow == nullptr) {
			txtImie->Clear();
			txtNazwisko->Clear();
			PokazFilmy(-1);
			return;
		}
		txtImie->Text = Convert::ToString(grdAktorzy->CurrentRow->Cells[L"Imie"]->Value);
		txtNazwisko->Text = Convert::ToString(grdAktorzy->CurrentRow->Cells[L"Nazwisko"]->Value);
		PokazFilmy(WybraneId());
	}

	private: System::Void btnOdswiez_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtSzukaj->Text->Length > 0) { txtSzukaj->Clear(); }  // wywoła TextChanged
		else { Odswiez(-1); }
	}

	private: System::Void grdAktorzy_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		grdAktorzy_SelectionChanged(sender, e);   // wczytaj dane klikniętego wiersza do pól
	}

	private: System::Void btnWyczysc_Click(System::Object^ sender, System::EventArgs^ e) {
		WyczyscPola();
	}

	private: System::Void btnDodaj_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!DaneSaPoprawne()) { return; }
		try {
			int noweId = AktorRepozytorium::Dodaj(
				txtImie->Text->Trim()->ToUpper(), txtNazwisko->Text->Trim()->ToUpper());
			// po wczytaniu listy: zaznacz nowy rekord i wyczyść pola (formularz gotowy na kolejny wpis)
			Odswiez(noweId, true, String::Format(L"Dodano aktora (id = {0})", noweId));
		}
		catch (Exception^ ex) {
			PokazBlad(ex);
		}
	}

	private: System::Void btnZapisz_Click(System::Object^ sender, System::EventArgs^ e) {
		int id = WybraneId();
		if (id < 0) {
			MessageBox::Show(L"Najpierw wybierz aktora z listy.");
			return;
		}
		if (!DaneSaPoprawne()) { return; }
		try {
			AktorRepozytorium::Zmien(id,
				txtImie->Text->Trim()->ToUpper(), txtNazwisko->Text->Trim()->ToUpper());
			Odswiez(id, false, String::Format(L"Zapisano zmiany (id = {0})", id));
		}
		catch (Exception^ ex) {
			PokazBlad(ex);
		}
	}

	private: System::Void btnUsun_Click(System::Object^ sender, System::EventArgs^ e) {
		int id = WybraneId();
		if (id < 0) {
			MessageBox::Show(L"Najpierw wybierz aktora z listy.");
			return;
		}
		String^ pytanie = String::Format(L"Czy na pewno usunąć: {0} {1}?",
			txtImie->Text, txtNazwisko->Text);
		if (MessageBox::Show(pytanie, L"Potwierdzenie", MessageBoxButtons::YesNo,
			MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		try {
			AktorRepozytorium::Usun(id);
			Odswiez(-1, false, String::Format(L"Usunięto aktora (id = {0})", id));
		}
		catch (Exception^ ex) {
			PokazBlad(ex);
		}
	}

	private: System::Void btnPoprzednia_Click(System::Object^ sender, System::EventArgs^ e) {
		if (stronaBiezaca > 0 && ZmianyWSiatceObsluzone()) {
			stronaBiezaca--;
			Odswiez(-1);
		}
	}

	private: System::Void btnNastepna_Click(System::Object^ sender, System::EventArgs^ e) {
		if (stronaBiezaca < liczbaStron - 1 && ZmianyWSiatceObsluzone()) {
			stronaBiezaca++;
			Odswiez(-1);
		}
	}

	private: System::Void cmbNaStrone_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (!formularzGotowy) { return; }
		stronaBiezaca = 0;
		Odswiez(WybraneId());   // zostań przy zaznaczonym aktorze
	}

	private: System::Void bwOdswiez_DoWork(System::Object^ sender, System::ComponentModel::DoWorkEventArgs^ e) {
		// wątek roboczy: tylko zapytanie do bazy, bez dotykania kontrolek
		try {
			e->Result = AktorRepozytorium::PobierzStrone(safe_cast<ParametryListy^>(e->Argument));
		}
		catch (Exception^ ex) {
			e->Result = ex;   // błąd pokażemy w wątku okna
		}
	}

	private: System::Void bwOdswiez_RunWorkerCompleted(System::Object^ sender, System::ComponentModel::RunWorkerCompletedEventArgs^ e) {
		this->UseWaitCursor = false;
		if (oczekujace != nullptr) {
			// w międzyczasie przyszło nowsze żądanie, więc ten wynik jest nieaktualny
			if (biezaceWyczysc) { oczekujaceWyczysc = true; }
			if (oczekujacyKomunikat == nullptr) { oczekujacyKomunikat = biezacyKomunikat; }
			if (oczekujace->IdDoZaznaczenia <= 0) { oczekujace->IdDoZaznaczenia = biezace->IdDoZaznaczenia; }
			UruchomOdswiezanie();
			return;
		}
		Exception^ blad = e->Error;
		if (blad == nullptr) { blad = dynamic_cast<Exception^>(e->Result); }
		if (blad != nullptr) {
			if (biezaceWyczysc) { WyczyscPola(); }
			PokazBlad(blad);
			return;
		}
		PokazListe(safe_cast<StronaListy^>(e->Result), biezace->IdDoZaznaczenia);
		if (biezaceWyczysc) { WyczyscPola(); }
		if (biezacyKomunikat != nullptr) { lblStatus->Text = biezacyKomunikat; }
	}

	private: System::Void bwFilmy_DoWork(System::Object^ sender, System::ComponentModel::DoWorkEventArgs^ e) {
		try {
			e->Result = FilmRepozytorium::PobierzDlaAktora(safe_cast<int>(e->Argument));
		}
		catch (Exception^ ex) {
			e->Result = ex;
		}
	}

	private: System::Void bwFilmy_RunWorkerCompleted(System::Object^ sender, System::ComponentModel::RunWorkerCompletedEventArgs^ e) {
		if (filmyCzekaja) {   // w międzyczasie wybrano innego aktora
			UruchomFilmy();
			return;
		}
		DataTable^ filmy = (e->Error == nullptr) ? dynamic_cast<DataTable^>(e->Result) : nullptr;
		if (filmy == nullptr) {
			grdFilmy->DataSource = nullptr;
			grpFilmy->Text = L"Filmy aktora (błąd odczytu)";
			filmyBiezaceId = 0;   // przy następnym wyborze spróbuj ponownie
			return;
		}
		grdFilmy->DataSource = filmy;
		UstawKolumnyFilmow();
		grpFilmy->Text = String::Format(L"Filmy aktora ({0})", filmy->Rows->Count);
	}

	private: System::Void chkEdycjaSiatki_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
		if (zmianaTrybuWToku) { return; }
		bool edycja = chkEdycjaSiatki->Checked;
		if (!edycja && !ZmianyWSiatceObsluzone()) {
			zmianaTrybuWToku = true;
			chkEdycjaSiatki->Checked = true;   // anulowano: zostajemy w trybie edycji
			zmianaTrybuWToku = false;
			return;
		}
		grdAktorzy->ReadOnly = !edycja;
		UstawKolumnyAktorow();
		btnZapiszSiatke->Enabled = edycja;
		grpDaneAktora->Enabled = !edycja;
		if (edycja) {
			lblStatus->Text = L"Edycja w siatce: zmień imię lub nazwisko, potem kliknij „Zapisz siatkę”";
		}
		else {
			lblStatus->Text = L"Edycja w siatce wyłączona";
		}
	}

	private: System::Void btnZapiszSiatke_Click(System::Object^ sender, System::EventArgs^ e) {
		ZapiszZmianyWSiatce(true);
	}

	private: System::Void grdAktorzy_CellValidating(System::Object^ sender, System::Windows::Forms::DataGridViewCellValidatingEventArgs^ e) {
		if (grdAktorzy->ReadOnly || e->RowIndex < 0) { return; }
		String^ kolumna = grdAktorzy->Columns[e->ColumnIndex]->Name;
		if (!kolumna->Equals(L"Imie") && !kolumna->Equals(L"Nazwisko")) { return; }
		if (String::IsNullOrWhiteSpace(Convert::ToString(e->FormattedValue))) {
			grdAktorzy->Rows[e->RowIndex]->ErrorText = L"Imię i nazwisko nie mogą być puste.";
			e->Cancel = true;
		}
	}

	private: System::Void grdAktorzy_CellEndEdit(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		grdAktorzy->Rows[e->RowIndex]->ErrorText = String::Empty;
		String^ kolumna = grdAktorzy->Columns[e->ColumnIndex]->Name;
		if (!kolumna->Equals(L"Imie") && !kolumna->Equals(L"Nazwisko")) { return; }
		DataGridViewCell^ komorka = grdAktorzy->Rows[e->RowIndex]->Cells[e->ColumnIndex];
		String^ tekst = Convert::ToString(komorka->Value);
		String^ poprawiony = tekst->Trim()->ToUpper();   // konwencja bazy sakila: wielkie litery
		if (!tekst->Equals(poprawiony)) { komorka->Value = poprawiony; }
	}

	private: System::Void FormAktorzy_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
		if (!ZmianyWSiatceObsluzone()) { e->Cancel = true; }
	}

	private: System::Void btnEksport_Click(System::Object^ sender, System::EventArgs^ e) {
		if (grdAktorzy->Rows->Count == 0) {
			MessageBox::Show(L"Lista jest pusta, nie ma czego zapisać.", L"Eksport CSV",
				MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}
		SaveFileDialog okno;
		okno.Title = L"Zapisz widoczną listę aktorów";
		okno.Filter = L"Plik CSV (*.csv)|*.csv|Wszystkie pliki (*.*)|*.*";
		okno.DefaultExt = L"csv";
		okno.FileName = String::Format(L"aktorzy_{0:yyyy-MM-dd_HHmm}.csv", DateTime::Now);
		if (okno.ShowDialog(this) != System::Windows::Forms::DialogResult::OK) { return; }
		try {
			int zapisane = ZapiszCsv(grdAktorzy, okno.FileName);
			lblStatus->Text = String::Format(L"Zapisano listę do pliku {0} (wierszy: {1})",
				System::IO::Path::GetFileName(okno.FileName), zapisane);
		}
		catch (Exception^ ex) {
			PokazBlad(ex);
		}
	}

	private: System::Void btnKategorie_Click(System::Object^ sender, System::EventArgs^ e) {
		FormKategorie okno;
		okno.ShowDialog(this);
		filmyBiezaceId = 0;          // nazwy kategorii mogły się zmienić: wczytaj filmy jeszcze raz
		PokazFilmy(WybraneId());
	}
	};
}
