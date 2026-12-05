COMPUTER WORLD — Multi-page edition
===================================

This upgraded version preserves the original Computer World design, colors,
interactive components, bilingual interface, login demo, number converter,
quiz, dashboard, and C++ code lab.

Pages:
- index.html          Home
- museum.html         Computer generations and history
- components.html     Hardware components explorer
- knowledge.html      Software, I/O, networks and digital safety
- how-it-works.html   Input / Process / Output / Storage simulation
- number-systems.html Binary, Decimal, Octal and Hexadecimal converter
- quiz.html           Knowledge quiz
- dashboard.html      Learning progress dashboard
- cpp-lab.html        C++ examples and code lab
- about.html          Project information

Shared files:
- style.css           Website styling
- app.js              Interactions and bilingual UI
- server.cpp          Optional small Windows C++ HTTP server

Run directly:
1. Keep all files in the same folder.
2. Open index.html in Chrome or Edge.
3. Use the sidebar to move between separate pages.
4. Each learning topic includes a button leading to the quiz.

Demo login:
Username: demo
Password: 1234

Optional local C++ server (Windows / MinGW):
g++ server.cpp -std=c++17 -o ComputerWorld.exe -lws2_32
ComputerWorld.exe
Then open http://localhost:8080

Important technical note:
The website interface is built with HTML, CSS and JavaScript. C++ is supplied
as an optional local HTTP server and in the learning code lab. A browser does
not render a website from C++ alone; HTML/CSS/JavaScript provide the front end.
The demo login and progress use browser localStorage and are not production
authentication or a server database. Images and Google Fonts need Internet access.
