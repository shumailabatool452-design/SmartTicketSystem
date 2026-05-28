
🎫 Smart Ticket System
C++/CLI Windows Forms DSA Project Visual Studio Dijkstra's Algorithm
A desktop application built in C++/CLI with Windows Forms that manages support tickets and calculates shortest travel routes between Pakistani cities using Dijkstra's Algorithm.

✨ Features
- Add, Delete, Search, and Resolve tickets
- Priority-based ticket processing (High / Medium / Low)
- Undo last action using stack
- View resolved ticket history
- Shortest route & ticket price calculator between cities
- Input validation (numeric ID only)
- Clean GUI with color-coded buttons

🧠 Data Structures Used
| Data Structure | Purpose |
|---|---|
| Priority Queue | Process tickets by priority |
| Stack | Undo last action & resolved history |
| Graph (Adjacency List) | City route map |
| Hash Map (unordered_map) | Fast ticket lookup by ID |

🗺️ Cities & Routes
The graph covers these Pakistani cities:
Lahore → Islamabad → Peshawar → Faisalabad → Multan → Karachi → Quetta
Ticket price is calculated at Rs. 5 per km using the shortest path.

🚀 How to Run
1. Open SmartTicketSystem.sln in Visual Studio 2019 or 2022
2. Set build configuration to x64 / Debug
3. Press F5 to build and run
📁 Project Structure
SmartTicketSystem/
├── CityGraph.h       ← Dijkstra's shortest path (graph)
├── TicketDSA.h       ← Ticket data structures (queue, stack, map)
├── MainForm.h        ← Main UI form
├── MainForm.cpp      ← Entry point
├── RouteForm         ← Route calculator UI
└── SmartTicketSystem.sln
👨‍💻 Tech Stack
- Language: C++/CLI
- Framework: Windows Forms (.NET)
- IDE: Visual Studio 2022
- Algorithm: Dijkstra's Shortest Path

📌 Course
Data Structures & Algorithms (DSA) — Semester Project
