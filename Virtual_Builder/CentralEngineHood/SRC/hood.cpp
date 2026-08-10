
#include "Application/Application.h"


int main(int argc, char* argv[]) {
	VBuild::Application app(600, 800);
	app.StartUp();
	app.RunApp();
}