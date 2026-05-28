#pragma once
#include "TicketDSA.h"
#include "CityGraph.h"
#include "RouteForm.h"
#include <msclr/marshal_cppstd.h>

namespace SmartTicketSystem {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	//using namespace System::Data;
	using namespace System::Drawing;

	public ref class MainForm : public System::Windows::Forms::Form
	{
	public:
		MainForm(void)
		{
			ticketSys = new TicketSystem();
			
			InitializeComponent();

			// Hide old city route controls - replaced by Route Planner form
			cmbSourceCity->Visible = false;
			cmbDestCity->Visible = false;
			lblSource->Visible = false;
			lblDest->Visible = false;
			lblRouteInfo->Visible = false;

			// Repurpose btnCalcRoute as Route Planner launcher
			btnCalcRoute->Text = L"Open Route Planner";
			btnCalcRoute->Location = System::Drawing::Point(550, 110);
			btnCalcRoute->Size = System::Drawing::Size(280, 50);
			btnCalcRoute->BackColor = System::Drawing::Color::FromArgb(26, 115, 232);
			btnCalcRoute->Font = gcnew System::Drawing::Font("Segoe UI", 12, System::Drawing::FontStyle::Bold);

			// ---- COLUMNS ----
			dgvTickets->Columns->Add("colID", "ID");
			dgvTickets->Columns->Add("colTitle", "Title");
			dgvTickets->Columns->Add("colDesc", "Description");
			dgvTickets->Columns->Add("colPriority", "Priority");
			dgvTickets->Columns->Add("colStatus", "Status");
			dgvTickets->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
			dgvTickets->ReadOnly = true;

			// ---- BUTTON COLORS ----
			btnAdd->BackColor = System::Drawing::Color::FromArgb(52, 152, 219);
			btnAdd->ForeColor = System::Drawing::Color::White;
			btnAdd->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			btnAdd->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold);

			btnResolve->BackColor = System::Drawing::Color::FromArgb(39, 174, 96);
			btnResolve->ForeColor = System::Drawing::Color::White;
			btnResolve->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			btnResolve->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold);

			btnDelete->BackColor = System::Drawing::Color::FromArgb(231, 76, 60);
			btnDelete->ForeColor = System::Drawing::Color::White;
			btnDelete->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			btnDelete->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold);

			btnSearch->BackColor = System::Drawing::Color::FromArgb(230, 126, 34);
			btnSearch->ForeColor = System::Drawing::Color::White;
			btnSearch->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			btnSearch->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold);

			btnUndo->BackColor = System::Drawing::Color::FromArgb(142, 68, 173);
			btnUndo->ForeColor = System::Drawing::Color::White;
			btnUndo->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			btnUndo->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold);

			btnHistory->BackColor = System::Drawing::Color::FromArgb(52, 73, 94);
			btnHistory->ForeColor = System::Drawing::Color::White;
			btnHistory->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			btnHistory->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold);

			// ---- FORM STYLING ----
			this->BackColor = System::Drawing::Color::FromArgb(236, 240, 241);

			// Title styling
			label1->ForeColor = System::Drawing::Color::FromArgb(44, 62, 80);
			label1->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 20, System::Drawing::FontStyle::Bold);

			// Label styling
			label2->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold);
			label2->ForeColor = System::Drawing::Color::FromArgb(44, 62, 80);
			label3->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold);
			label3->ForeColor = System::Drawing::Color::FromArgb(44, 62, 80);
			label4->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold);
			label4->ForeColor = System::Drawing::Color::FromArgb(44, 62, 80);
			label5->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold);
			label5->ForeColor = System::Drawing::Color::FromArgb(44, 62, 80);

			// TextBox styling
			txtID->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 10);
			txtTitle->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 10);
			txtDesc->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 10);
			cmbPriority->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 10);

			// ---- DATAGRIDVIEW STYLING ----
			dgvTickets->BackgroundColor = System::Drawing::Color::White;
			dgvTickets->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			dgvTickets->ColumnHeadersDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(44, 62, 80);
			dgvTickets->ColumnHeadersDefaultCellStyle->ForeColor = System::Drawing::Color::White;
			dgvTickets->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold);
			dgvTickets->EnableHeadersVisualStyles = false;
			dgvTickets->RowTemplate->Height = 32;
			dgvTickets->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9);
			dgvTickets->GridColor = System::Drawing::Color::FromArgb(189, 195, 199);

			// ---- STATUS BAR ----
			statusBar->BackColor = System::Drawing::Color::FromArgb(44, 62, 80);
			statusBar->ForeColor = System::Drawing::Color::White;
			statusBar->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold);
			updateStatusBar();

			// ---- INPUT VALIDATION: only numbers in txtID ----
			txtID->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MainForm::txtID_KeyPress);
		}

		// ---- STATUS BAR UPDATE ----
		void updateStatusBar() {
			int total = 0;
			int high = 0, medium = 0, low = 0;
			Ticket* curr = ticketSys->head;
			while (curr) {
				total++;
				if (curr->priority == "High")        high++;
				else if (curr->priority == "Medium") medium++;
				else                                  low++;
				curr = curr->next;
			}
			statusBar->Text = "   Total Tickets: " + Convert::ToString(total) +
				"     |     High: " + Convert::ToString(high) +
				"     |     Medium: " + Convert::ToString(medium) +
				"     |     Low: " + Convert::ToString(low);
		}

		// ---- REFRESH GRID ----
		void refreshGrid() {
			dgvTickets->Rows->Clear();
			Ticket* curr = ticketSys->head;
			while (curr) {
				String^ sid = Convert::ToString(curr->id);
				String^ stitle = System::Runtime::InteropServices::Marshal::PtrToStringAnsi(
					(IntPtr)(void*)curr->title.c_str());
				String^ sdesc = System::Runtime::InteropServices::Marshal::PtrToStringAnsi(
					(IntPtr)(void*)curr->description.c_str());
				String^ sprio = System::Runtime::InteropServices::Marshal::PtrToStringAnsi(
					(IntPtr)(void*)curr->priority.c_str());
				String^ sstatus = curr->resolved ? "Resolved" : "Open";

				int rowIndex = dgvTickets->Rows->Add(sid, stitle, sdesc, sprio, sstatus);

				// Color rows by priority
				if (curr->priority == "High") {
					dgvTickets->Rows[rowIndex]->DefaultCellStyle->BackColor =
						System::Drawing::Color::FromArgb(255, 182, 182);
					dgvTickets->Rows[rowIndex]->DefaultCellStyle->ForeColor =
						System::Drawing::Color::FromArgb(150, 0, 0);
				}
				else if (curr->priority == "Medium") {
					dgvTickets->Rows[rowIndex]->DefaultCellStyle->BackColor =
						System::Drawing::Color::FromArgb(255, 243, 176);
					dgvTickets->Rows[rowIndex]->DefaultCellStyle->ForeColor =
						System::Drawing::Color::FromArgb(130, 100, 0);
				}
				else {
					dgvTickets->Rows[rowIndex]->DefaultCellStyle->BackColor =
						System::Drawing::Color::FromArgb(180, 242, 182);
					dgvTickets->Rows[rowIndex]->DefaultCellStyle->ForeColor =
						System::Drawing::Color::FromArgb(0, 100, 0);
				}
				curr = curr->next;
			}
			updateStatusBar();
		}

	protected:
		~MainForm()
		{
			if (components) { delete components; }
			delete ticketSys;
		}

	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ txtID;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::TextBox^ txtTitle;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::TextBox^ txtDesc;
	private: System::Windows::Forms::ComboBox^ cmbPriority;
	private: System::Windows::Forms::Button^ btnAdd;
	private: System::Windows::Forms::Button^ btnResolve;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnSearch;
	private: System::Windows::Forms::Button^ btnUndo;
	private: System::Windows::Forms::Button^ btnHistory;
	private: System::Windows::Forms::DataGridView^ dgvTickets;
	private: System::Windows::Forms::Label^ statusBar;
	private: System::Windows::Forms::Label^ lblSource;
	private: System::Windows::Forms::ComboBox^ cmbSourceCity;
	private: System::Windows::Forms::Label^ lblDest;
	private: System::Windows::Forms::ComboBox^ cmbDestCity;
	private: System::Windows::Forms::Button^ btnCalcRoute;
	private: System::Windows::Forms::Label^ lblRouteInfo;

	private:
		System::ComponentModel::Container^ components;
		TicketSystem* ticketSys;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->txtID = (gcnew System::Windows::Forms::TextBox());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->txtTitle = (gcnew System::Windows::Forms::TextBox());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->txtDesc = (gcnew System::Windows::Forms::TextBox());
			this->cmbPriority = (gcnew System::Windows::Forms::ComboBox());
			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnResolve = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->btnUndo = (gcnew System::Windows::Forms::Button());
			this->btnHistory = (gcnew System::Windows::Forms::Button());
			this->dgvTickets = (gcnew System::Windows::Forms::DataGridView());
			this->statusBar = (gcnew System::Windows::Forms::Label());
			this->lblSource = (gcnew System::Windows::Forms::Label());
			this->cmbSourceCity = (gcnew System::Windows::Forms::ComboBox());
			this->lblDest = (gcnew System::Windows::Forms::Label());
			this->cmbDestCity = (gcnew System::Windows::Forms::ComboBox());
			this->btnCalcRoute = (gcnew System::Windows::Forms::Button());
			this->lblRouteInfo = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTickets))->BeginInit();
			this->SuspendLayout();
			// label1 - title
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold));
			this->label1->Location = System::Drawing::Point(250, 25);
			this->label1->Name = L"label1";
			this->label1->TabIndex = 0;
			this->label1->Text = L"Smart Ticket System";
			// label2 - Ticket ID
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(80, 110);
			this->label2->Name = L"label2";
			this->label2->TabIndex = 1;
			this->label2->Text = L"Ticket ID:";
			// txtID
			this->txtID->Location = System::Drawing::Point(220, 107);
			this->txtID->Name = L"txtID";
			this->txtID->Size = System::Drawing::Size(150, 26);
			this->txtID->TabIndex = 2;
			// label3 - Title
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(80, 160);
			this->label3->Name = L"label3";
			this->label3->TabIndex = 3;
			this->label3->Text = L"Title:";
			// txtTitle
			this->txtTitle->Location = System::Drawing::Point(220, 157);
			this->txtTitle->Name = L"txtTitle";
			this->txtTitle->Size = System::Drawing::Size(300, 26);
			this->txtTitle->TabIndex = 4;
			// label5 - Description
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(80, 215);
			this->label5->Name = L"label5";
			this->label5->TabIndex = 6;
			this->label5->Text = L"Description:";
			// txtDesc
			this->txtDesc->Location = System::Drawing::Point(220, 210);
			this->txtDesc->Multiline = true;
			this->txtDesc->Name = L"txtDesc";
			this->txtDesc->Size = System::Drawing::Size(300, 55);
			this->txtDesc->TabIndex = 8;
			// label4 - Priority
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(80, 285);
			this->label4->Name = L"label4";
			this->label4->TabIndex = 5;
			this->label4->Text = L"Priority:";
			// cmbPriority
			this->cmbPriority->FormattingEnabled = true;
			this->cmbPriority->Items->AddRange(gcnew cli::array< System::Object^ >(3) { L"High", L"Medium", L"Low" });
			this->cmbPriority->Location = System::Drawing::Point(220, 282);
			this->cmbPriority->Name = L"cmbPriority";
			this->cmbPriority->Size = System::Drawing::Size(150, 28);
			this->cmbPriority->TabIndex = 9;
			// btnAdd
			this->btnAdd->Location = System::Drawing::Point(20, 345);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(120, 38);
			this->btnAdd->TabIndex = 10;
			this->btnAdd->Text = L"Add Ticket";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &MainForm::btnAdd_Click);
			// btnResolve
			this->btnResolve->Location = System::Drawing::Point(155, 345);
			this->btnResolve->Name = L"btnResolve";
			this->btnResolve->Size = System::Drawing::Size(120, 38);
			this->btnResolve->TabIndex = 11;
			this->btnResolve->Text = L"Resolve";
			this->btnResolve->UseVisualStyleBackColor = true;
			this->btnResolve->Click += gcnew System::EventHandler(this, &MainForm::btnResolve_Click);
			// btnDelete
			this->btnDelete->Location = System::Drawing::Point(290, 345);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(120, 38);
			this->btnDelete->TabIndex = 12;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &MainForm::btnDelete_Click);
			// btnSearch
			this->btnSearch->Location = System::Drawing::Point(425, 345);
			this->btnSearch->Name = L"btnSearch";
			this->btnSearch->Size = System::Drawing::Size(120, 38);
			this->btnSearch->TabIndex = 13;
			this->btnSearch->Text = L"Search";
			this->btnSearch->UseVisualStyleBackColor = true;
			this->btnSearch->Click += gcnew System::EventHandler(this, &MainForm::btnSearch_Click);
			// btnUndo
			this->btnUndo->Location = System::Drawing::Point(560, 345);
			this->btnUndo->Name = L"btnUndo";
			this->btnUndo->Size = System::Drawing::Size(120, 38);
			this->btnUndo->TabIndex = 14;
			this->btnUndo->Text = L"Undo";
			this->btnUndo->UseVisualStyleBackColor = true;
			this->btnUndo->Click += gcnew System::EventHandler(this, &MainForm::btnUndo_Click);
			// btnHistory
			this->btnHistory->Location = System::Drawing::Point(695, 345);
			this->btnHistory->Name = L"btnHistory";
			this->btnHistory->Size = System::Drawing::Size(120, 38);
			this->btnHistory->TabIndex = 15;
			this->btnHistory->Text = L"History";
			this->btnHistory->UseVisualStyleBackColor = true;
			this->btnHistory->Click += gcnew System::EventHandler(this, &MainForm::btnHistory_Click);
			// dgvTickets
			this->dgvTickets->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvTickets->Location = System::Drawing::Point(12, 445);
			this->dgvTickets->Name = L"dgvTickets";
			this->dgvTickets->RowHeadersWidth = 62;
			this->dgvTickets->RowTemplate->Height = 32;
			this->dgvTickets->Size = System::Drawing::Size(850, 220);
			this->dgvTickets->TabIndex = 16;
			// statusBar
			this->statusBar->AutoSize = false;
			this->statusBar->Location = System::Drawing::Point(0, 398);
			this->statusBar->Name = L"statusBar";
			this->statusBar->Size = System::Drawing::Size(878, 35);
			this->statusBar->TabIndex = 17;
			this->statusBar->Text = L"   Total Tickets: 0  |  High: 0  |  Medium: 0  |  Low: 0";
			this->statusBar->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// lblSource
			this->lblSource->AutoSize = true;
			this->lblSource->Location = System::Drawing::Point(550, 110);
			this->lblSource->Name = L"lblSource";
			this->lblSource->Text = L"Source City:";
			this->lblSource->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
			this->lblSource->ForeColor = System::Drawing::Color::FromArgb(44, 62, 80);
			// cmbSourceCity
			this->cmbSourceCity->FormattingEnabled = true;
			this->cmbSourceCity->Location = System::Drawing::Point(680, 107);
			this->cmbSourceCity->Name = L"cmbSourceCity";
			this->cmbSourceCity->Size = System::Drawing::Size(150, 28);
			this->cmbSourceCity->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			// lblDest
			this->lblDest->AutoSize = true;
			this->lblDest->Location = System::Drawing::Point(550, 160);
			this->lblDest->Name = L"lblDest";
			this->lblDest->Text = L"Dest City:";
			this->lblDest->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
			this->lblDest->ForeColor = System::Drawing::Color::FromArgb(44, 62, 80);
			// cmbDestCity
			this->cmbDestCity->FormattingEnabled = true;
			this->cmbDestCity->Location = System::Drawing::Point(680, 157);
			this->cmbDestCity->Name = L"cmbDestCity";
			this->cmbDestCity->Size = System::Drawing::Size(150, 28);
			this->cmbDestCity->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			// btnCalcRoute
			this->btnCalcRoute->Location = System::Drawing::Point(550, 210);
			this->btnCalcRoute->Name = L"btnCalcRoute";
			this->btnCalcRoute->Size = System::Drawing::Size(280, 38);
			this->btnCalcRoute->Text = L"Calculate Route && Price";
			this->btnCalcRoute->UseVisualStyleBackColor = true;
			this->btnCalcRoute->BackColor = System::Drawing::Color::FromArgb(41, 128, 185);
			this->btnCalcRoute->ForeColor = System::Drawing::Color::White;
			this->btnCalcRoute->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnCalcRoute->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
			this->btnCalcRoute->Click += gcnew System::EventHandler(this, &MainForm::btnCalcRoute_Click);
			// lblRouteInfo
			this->lblRouteInfo->Location = System::Drawing::Point(550, 260);
			this->lblRouteInfo->Name = L"lblRouteInfo";
			this->lblRouteInfo->Size = System::Drawing::Size(280, 70);
			this->lblRouteInfo->Text = L"Select cities to calculate distance and ticket price.";
			this->lblRouteInfo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Italic));
			this->lblRouteInfo->ForeColor = System::Drawing::Color::FromArgb(44, 62, 80);
			// MainForm
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(878, 700);
			this->Controls->Add(this->statusBar);
			this->Controls->Add(this->dgvTickets);
			this->Controls->Add(this->lblRouteInfo);
			this->Controls->Add(this->btnCalcRoute);
			this->Controls->Add(this->cmbDestCity);
			this->Controls->Add(this->lblDest);
			this->Controls->Add(this->cmbSourceCity);
			this->Controls->Add(this->lblSource);
			this->Controls->Add(this->btnHistory);
			this->Controls->Add(this->btnUndo);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnResolve);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->cmbPriority);
			this->Controls->Add(this->txtDesc);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->txtTitle);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->txtID);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Name = L"MainForm";
			this->Text = L"Smart Ticket System";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTickets))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

		// ---- INPUT VALIDATION: only numbers allowed in txtID ----
	private: System::Void txtID_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e) {
		if (!Char::IsDigit(e->KeyChar) && e->KeyChar != '\b') {
			e->Handled = true;
			MessageBox::Show("Ticket ID must be a number!", "Invalid Input");
		}
	}

	private: System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtID->Text == "" || txtTitle->Text == "" || txtDesc->Text == "" || cmbPriority->Text == "") {
			MessageBox::Show("Please fill all fields!", "Error");
			return;
		}
		int id = int::Parse(txtID->Text);
		if (ticketSys->isDuplicateID(id)) {
			MessageBox::Show("Ticket ID already exists!", "Error");
			return;
		}
		string title = msclr::interop::marshal_as<string>(txtTitle->Text);
		string desc = msclr::interop::marshal_as<string>(txtDesc->Text);
		string prio = msclr::interop::marshal_as<string>(cmbPriority->Text);
		ticketSys->addTicket(id, title, desc, prio);
		MessageBox::Show("Ticket Added Successfully!", "Success");
		txtID->Text = "";
		txtTitle->Text = "";
		txtDesc->Text = "";
		cmbPriority->SelectedIndex = -1;
		refreshGrid();
	}

	private: System::Void btnResolve_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtID->Text == "") {
			MessageBox::Show("Enter Ticket ID to resolve!", "Error");
			return;
		}
		int id = int::Parse(txtID->Text);
		if (ticketSys->searchTicket(id) == nullptr) {
			MessageBox::Show("Ticket ID not found!", "Error");
			return;
		}
		ticketSys->resolveTicket(id);
		MessageBox::Show("Ticket Resolved!", "Success");
		txtID->Text = "";
		refreshGrid();
	}

	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtID->Text == "") {
			MessageBox::Show("Enter Ticket ID to delete!", "Error");
			return;
		}
		int id = int::Parse(txtID->Text);
		if (ticketSys->searchTicket(id) == nullptr) {
			MessageBox::Show("Ticket ID not found!", "Error");
			return;
		}
		ticketSys->deleteTicket(id);
		MessageBox::Show("Ticket Deleted!", "Success");
		txtID->Text = "";
		refreshGrid();
	}

	private: System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtID->Text == "") {
			MessageBox::Show("Enter Ticket ID to search!", "Error");
			return;
		}
		int id = int::Parse(txtID->Text);
		Ticket* t = ticketSys->searchTicket(id);
		if (t == nullptr) {
			MessageBox::Show("Ticket not found!", "Error");
			return;
		}
		String^ msg = "ID: " + Convert::ToString(t->id) +
			"\nTitle: " + gcnew String(t->title.c_str(), 0, t->title.length()) +
			"\nDescription: " + gcnew String(t->description.c_str()) +
			"\nPriority: " + gcnew String(t->priority.c_str()) +
			"\nStatus: " + (t->resolved ? "Resolved" : "Open");
		MessageBox::Show(msg, "Ticket Found");
	}

	private: System::Void btnUndo_Click(System::Object^ sender, System::EventArgs^ e) {
		if (ticketSys->undoStack.empty()) {
			MessageBox::Show("Nothing to undo!", "Error");
			return;
		}
		ticketSys->undoLastAction();
		MessageBox::Show("Last action undone!", "Success");
		refreshGrid();
	}

	private: System::Void btnHistory_Click(System::Object^ sender, System::EventArgs^ e) {
		if (ticketSys->resolvedHistory.empty()) {
			MessageBox::Show("No resolved tickets yet!", "Info");
			return;
		}
		String^ history = "Resolved Tickets:\n\n";
		stack<Ticket*> temp = ticketSys->resolvedHistory;
		while (!temp.empty()) {
			Ticket* t = temp.top(); temp.pop();
			history += "ID: " + Convert::ToString(t->id) +
				" | " + gcnew String(t->title.c_str(), 0, t->title.length()) +
				" | " + gcnew String(t->priority.c_str()) + "\n";
		}
		MessageBox::Show(history, "Resolved History");
	}

	private: System::Void btnCalcRoute_Click(System::Object^ sender, System::EventArgs^ e) {
		RouteForm^ routeForm = gcnew RouteForm();
		routeForm->ShowDialog();
	}
	};
}
