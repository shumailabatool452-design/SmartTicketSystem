#pragma once
#include "CityGraph.h"
#include <msclr/marshal_cppstd.h>
#include <tuple>

namespace SmartTicketSystem {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Drawing::Drawing2D;
	using namespace System::Windows::Forms;
	using namespace System::Collections::Generic;

	public ref class RouteForm : public Form {
	private:
		CityGraph* graph;
		Panel^ sidePanel;
		Panel^ mapPanel;
		ComboBox^ cmbFrom;
		ComboBox^ cmbTo;
		Button^ btnSearch;
		Button^ btnSwap;
		Label^ lblResultInfo;
		Label^ lblHeader;

		Dictionary<String^, Point>^ cityPos;
		List<String^>^ currentRoute;
		String^ selectedSrc;
		String^ selectedDest;
		int currentDistance;

	public:
		RouteForm() {
			graph = new CityGraph();
			graph->addEdge("Lahore", "Islamabad", 380);
			graph->addEdge("Lahore", "Faisalabad", 180);
			graph->addEdge("Islamabad", "Peshawar", 185);
			graph->addEdge("Lahore", "Multan", 350);
			graph->addEdge("Multan", "Karachi", 900);
			graph->addEdge("Islamabad", "Karachi", 1400);
			graph->addEdge("Faisalabad", "Multan", 240);
			graph->addEdge("Quetta", "Karachi", 680);
			graph->addEdge("Quetta", "Multan", 600);
			graph->addEdge("Islamabad", "Multan", 480);
			graph->addEdge("Peshawar", "Quetta", 850);

			currentRoute = nullptr;
			selectedSrc = "";
			selectedDest = "";
			currentDistance = 0;

			cityPos = gcnew Dictionary<String^, Point>();
			cityPos->Add("Peshawar", Point(180, 70));
			cityPos->Add("Islamabad", Point(310, 105));
			cityPos->Add("Lahore", Point(500, 190));
			cityPos->Add("Faisalabad", Point(400, 260));
			cityPos->Add("Multan", Point(330, 370));
			cityPos->Add("Quetta", Point(110, 390));
			cityPos->Add("Karachi", Point(210, 530));

			InitUI();
		}

	protected:
		~RouteForm() { delete graph; }

	private:
		void InitUI() {
			this->Text = L"Route Planner - Smart Ticket System";
			this->ClientSize = Drawing::Size(1050, 620);
			this->StartPosition = FormStartPosition::CenterScreen;
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->BackColor = Color::FromArgb(242, 239, 233);

			// === SIDE PANEL ===
			sidePanel = gcnew Panel();
			sidePanel->Location = Point(0, 0);
			sidePanel->Size = Drawing::Size(300, 620);
			sidePanel->BackColor = Color::White;

			// Header
			lblHeader = gcnew Label();
			lblHeader->Text = L"   \x1F5FA  Route Planner";
			lblHeader->Location = Point(0, 0);
			lblHeader->Size = Drawing::Size(300, 55);
			lblHeader->BackColor = Color::FromArgb(26, 115, 232);
			lblHeader->ForeColor = Color::White;
			lblHeader->Font = gcnew Drawing::Font("Segoe UI", 16, FontStyle::Bold);
			lblHeader->TextAlign = ContentAlignment::MiddleLeft;
			sidePanel->Controls->Add(lblHeader);

			// From label
			Label^ lblFrom = gcnew Label();
			lblFrom->Text = L"\x25CF  Departure";
			lblFrom->Location = Point(20, 75);
			lblFrom->AutoSize = true;
			lblFrom->Font = gcnew Drawing::Font("Segoe UI", 10, FontStyle::Bold);
			lblFrom->ForeColor = Color::FromArgb(234, 67, 53);
			sidePanel->Controls->Add(lblFrom);

			// From combo
			cmbFrom = gcnew ComboBox();
			cmbFrom->Location = Point(20, 100);
			cmbFrom->Size = Drawing::Size(260, 30);
			cmbFrom->Font = gcnew Drawing::Font("Segoe UI", 11);
			cmbFrom->DropDownStyle = ComboBoxStyle::DropDownList;
			cmbFrom->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			sidePanel->Controls->Add(cmbFrom);

			// Swap button
			btnSwap = gcnew Button();
			btnSwap->Text = L"\x21C5";
			btnSwap->Location = Point(130, 138);
			btnSwap->Size = Drawing::Size(40, 28);
			btnSwap->Font = gcnew Drawing::Font("Segoe UI", 12, FontStyle::Bold);
			btnSwap->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			btnSwap->BackColor = Color::FromArgb(241, 243, 244);
			btnSwap->ForeColor = Color::FromArgb(95, 99, 104);
			btnSwap->Cursor = Cursors::Hand;
			btnSwap->Click += gcnew EventHandler(this, &RouteForm::btnSwap_Click);
			sidePanel->Controls->Add(btnSwap);

			// To label
			Label^ lblTo = gcnew Label();
			lblTo->Text = L"\x25CF  Destination";
			lblTo->Location = Point(20, 175);
			lblTo->AutoSize = true;
			lblTo->Font = gcnew Drawing::Font("Segoe UI", 10, FontStyle::Bold);
			lblTo->ForeColor = Color::FromArgb(52, 168, 83);
			sidePanel->Controls->Add(lblTo);

			// To combo
			cmbTo = gcnew ComboBox();
			cmbTo->Location = Point(20, 200);
			cmbTo->Size = Drawing::Size(260, 30);
			cmbTo->Font = gcnew Drawing::Font("Segoe UI", 11);
			cmbTo->DropDownStyle = ComboBoxStyle::DropDownList;
			cmbTo->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			sidePanel->Controls->Add(cmbTo);

			// Search button
			btnSearch = gcnew Button();
			btnSearch->Text = L"Get Directions";
			btnSearch->Location = Point(20, 250);
			btnSearch->Size = Drawing::Size(260, 45);
			btnSearch->Font = gcnew Drawing::Font("Segoe UI", 12, FontStyle::Bold);
			btnSearch->BackColor = Color::FromArgb(26, 115, 232);
			btnSearch->ForeColor = Color::White;
			btnSearch->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			btnSearch->Cursor = Cursors::Hand;
			btnSearch->Click += gcnew EventHandler(this, &RouteForm::btnSearch_Click);
			sidePanel->Controls->Add(btnSearch);

			// Separator
			Label^ sep = gcnew Label();
			sep->Location = Point(15, 310);
			sep->Size = Drawing::Size(270, 2);
			sep->BackColor = Color::FromArgb(218, 220, 224);
			sidePanel->Controls->Add(sep);

			// Result info
			lblResultInfo = gcnew Label();
			lblResultInfo->Text = L"Select departure and destination\ncities, then click 'Get Directions'\nto see the route, distance and\nticket price.";
			lblResultInfo->Location = Point(20, 325);
			lblResultInfo->Size = Drawing::Size(260, 280);
			lblResultInfo->Font = gcnew Drawing::Font("Segoe UI", 10);
			lblResultInfo->ForeColor = Color::FromArgb(95, 99, 104);
			sidePanel->Controls->Add(lblResultInfo);

			this->Controls->Add(sidePanel);

			// === MAP PANEL ===
			mapPanel = gcnew Panel();
			mapPanel->Location = Point(300, 0);
			mapPanel->Size = Drawing::Size(750, 620);
			mapPanel->BackColor = Color::FromArgb(242, 239, 233);
			mapPanel->Paint += gcnew PaintEventHandler(this, &RouteForm::mapPanel_Paint);
			this->Controls->Add(mapPanel);

			// Populate combos
			for each (KeyValuePair<String^, Point> kvp in cityPos) {
				cmbFrom->Items->Add(kvp.Key);
				cmbTo->Items->Add(kvp.Key);
			}
		}

		// === PAINT MAP ===
		void mapPanel_Paint(Object^ sender, PaintEventArgs^ e) {
			Graphics^ g = e->Graphics;
			g->SmoothingMode = SmoothingMode::AntiAlias;
			g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAlias;

			// Background
			g->Clear(Color::FromArgb(242, 239, 233));

			// Subtle grid
			Pen^ gridPen = gcnew Pen(Color::FromArgb(225, 222, 216), 1);
			for (int x = 0; x < mapPanel->Width; x += 60)
				g->DrawLine(gridPen, x, 0, x, mapPanel->Height);
			for (int y = 0; y < mapPanel->Height; y += 60)
				g->DrawLine(gridPen, 0, y, mapPanel->Width, y);

			// Title watermark
			g->DrawString("Pakistan", gcnew Drawing::Font("Segoe UI", 28, FontStyle::Bold),
				gcnew SolidBrush(Color::FromArgb(40, 150, 150, 150)), 530, 20);

			// Draw all edges (roads)
			vector<tuple<string, string, int>> edges = graph->getEdges();
			Pen^ roadPen = gcnew Pen(Color::FromArgb(190, 190, 190), 3);
			roadPen->DashStyle = DashStyle::Solid;
			Drawing::Font^ distFont = gcnew Drawing::Font("Segoe UI", 8);
			SolidBrush^ distBrush = gcnew SolidBrush(Color::FromArgb(120, 120, 120));

			for (auto& edge : edges) {
				String^ c1 = gcnew String(get<0>(edge).c_str());
				String^ c2 = gcnew String(get<1>(edge).c_str());
				int dist = get<2>(edge);

				if (cityPos->ContainsKey(c1) && cityPos->ContainsKey(c2)) {
					Point p1 = cityPos[c1];
					Point p2 = cityPos[c2];
					g->DrawLine(roadPen, p1, p2);

					// Distance label at midpoint
					int mx = (p1.X + p2.X) / 2;
					int my = (p1.Y + p2.Y) / 2;
					String^ label = Convert::ToString(dist) + " km";
					SizeF sz = g->MeasureString(label, distFont);
					g->FillRectangle(gcnew SolidBrush(Color::FromArgb(200, 255, 255, 255)),
						(float)mx - sz.Width / 2 - 2, (float)my - sz.Height / 2 - 1, sz.Width + 4, sz.Height + 2);
					g->DrawString(label, distFont, distBrush, (float)mx - sz.Width / 2, (float)my - sz.Height / 2);
				}
			}

			// Draw active route (highlighted)
			if (currentRoute != nullptr && currentRoute->Count > 1) {
				Pen^ routePen = gcnew Pen(Color::FromArgb(66, 133, 244), 5);
				for (int i = 0; i < currentRoute->Count - 1; i++) {
					if (cityPos->ContainsKey(currentRoute[i]) && cityPos->ContainsKey(currentRoute[i + 1])) {
						Point p1 = cityPos[currentRoute[i]];
						Point p2 = cityPos[currentRoute[i + 1]];
						g->DrawLine(routePen, p1, p2);

						// Animated arrow at midpoint
						int ax = (p1.X + p2.X) / 2;
						int ay = (p1.Y + p2.Y) / 2;
						g->FillEllipse(gcnew SolidBrush(Color::FromArgb(66, 133, 244)), ax - 5, ay - 5, 10, 10);
					}
				}
			}

			// Draw city markers
			Drawing::Font^ cityFont = gcnew Drawing::Font("Segoe UI", 10, FontStyle::Bold);
			for each (KeyValuePair<String^, Point> kvp in cityPos) {
				Point p = kvp.Value;
				int r = 9;
				Color fillColor = Color::FromArgb(95, 99, 104);
				Color borderColor = Color::White;

				// Check if this is src/dest/route
				bool isSrc = (kvp.Key == selectedSrc);
				bool isDest = (kvp.Key == selectedDest);
				bool isRoute = false;
				if (currentRoute != nullptr) {
					for (int i = 0; i < currentRoute->Count; i++) {
						if (currentRoute[i] == kvp.Key) { isRoute = true; break; }
					}
				}

				if (isSrc) { fillColor = Color::FromArgb(234, 67, 53); r = 12; }
				else if (isDest) { fillColor = Color::FromArgb(52, 168, 83); r = 12; }
				else if (isRoute) { fillColor = Color::FromArgb(66, 133, 244); r = 10; }

				// Shadow
				g->FillEllipse(gcnew SolidBrush(Color::FromArgb(50, 0, 0, 0)),
					p.X - r + 2, p.Y - r + 2, r * 2, r * 2);
				// Marker
				g->FillEllipse(gcnew SolidBrush(fillColor), p.X - r, p.Y - r, r * 2, r * 2);
				g->DrawEllipse(gcnew Pen(borderColor, 2), p.X - r, p.Y - r, r * 2, r * 2);
				// Inner dot
				g->FillEllipse(gcnew SolidBrush(Color::White), p.X - 3, p.Y - 3, 6, 6);

				// City name
				SizeF nameSize = g->MeasureString(kvp.Key, cityFont);
				float lx = p.X - nameSize.Width / 2;
				float ly = (float)p.Y + r + 4;
				g->FillRectangle(gcnew SolidBrush(Color::FromArgb(180, 255, 255, 255)),
					lx - 3, ly - 1, nameSize.Width + 6, nameSize.Height + 2);
				g->DrawString(kvp.Key, cityFont, gcnew SolidBrush(Color::FromArgb(60, 64, 67)), lx, ly);
			}

			// Legend
			int lgy = mapPanel->Height - 50;
			g->FillRectangle(gcnew SolidBrush(Color::FromArgb(200, 255, 255, 255)), 10, lgy - 5, 350, 45);
			Drawing::Font^ legFont = gcnew Drawing::Font("Segoe UI", 8);
			g->FillEllipse(gcnew SolidBrush(Color::FromArgb(234, 67, 53)), 20, lgy + 3, 10, 10);
			g->DrawString("Departure", legFont, gcnew SolidBrush(Color::Gray), 35, lgy);
			g->FillEllipse(gcnew SolidBrush(Color::FromArgb(52, 168, 83)), 120, lgy + 3, 10, 10);
			g->DrawString("Destination", legFont, gcnew SolidBrush(Color::Gray), 135, lgy);
			g->DrawLine(gcnew Pen(Color::FromArgb(66, 133, 244), 3), 230, lgy + 8, 260, lgy + 8);
			g->DrawString("Route", legFont, gcnew SolidBrush(Color::Gray), 265, lgy);
		}

		// === EVENT HANDLERS ===
		void btnSwap_Click(Object^ sender, EventArgs^ e) {
			int tempIdx = cmbFrom->SelectedIndex;
			cmbFrom->SelectedIndex = cmbTo->SelectedIndex;
			cmbTo->SelectedIndex = tempIdx;
		}

		void btnSearch_Click(Object^ sender, EventArgs^ e) {
			if (cmbFrom->SelectedIndex == -1 || cmbTo->SelectedIndex == -1) {
				MessageBox::Show("Please select both departure and destination cities!", "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			string src = msclr::interop::marshal_as<string>(cmbFrom->SelectedItem->ToString());
			string dest = msclr::interop::marshal_as<string>(cmbTo->SelectedItem->ToString());
			selectedSrc = gcnew String(src.c_str());
			selectedDest = gcnew String(dest.c_str());

			if (src == dest) {
				currentRoute = nullptr;
				currentDistance = 0;
				lblResultInfo->ForeColor = Color::FromArgb(234, 67, 53);
				lblResultInfo->Text = "Departure and destination\ncannot be the same city!";
				mapPanel->Invalidate();
				return;
			}

			vector<string> path;
			int distance = graph->shortestPath(src, dest, path);

			if (distance == -1) {
				currentRoute = nullptr;
				lblResultInfo->ForeColor = Color::FromArgb(234, 67, 53);
				lblResultInfo->Text = "No route found!";
			}
			else {
				currentDistance = distance;
				int price = distance * 5;
				currentRoute = gcnew List<String^>();
				for (auto& c : path) currentRoute->Add(gcnew String(c.c_str()));

				// Build step-by-step route text
				String^ info = "ROUTE DETAILS\n";
				info += "______________________________\n\n";

				for (int i = 0; i < currentRoute->Count; i++) {
					if (i == 0) info += "\x25CF  " + currentRoute[i] + "  (Start)\n";
					else if (i == currentRoute->Count - 1) info += "\x25CF  " + currentRoute[i] + "  (End)\n";
					else info += "\x25CF  " + currentRoute[i] + "\n";

					if (i < currentRoute->Count - 1) {
						string a = msclr::interop::marshal_as<string>(currentRoute[i]);
						string b = msclr::interop::marshal_as<string>(currentRoute[i + 1]);
						int seg = graph->getEdgeDistance(a, b);
						info += "     |  " + Convert::ToString(seg) + " km\n";
					}
				}

				info += "______________________________\n\n";
				info += "Total Distance:  " + Convert::ToString(distance) + " km\n";
				info += "Ticket Price:     Rs. " + Convert::ToString(price) + "\n";
				info += "Rate:                Rs. 5/km";

				lblResultInfo->ForeColor = Color::FromArgb(32, 33, 36);
				lblResultInfo->Text = info;
			}

			mapPanel->Invalidate();
		}
	};
}
