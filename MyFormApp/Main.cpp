#include "CameraForm.h"

using namespace MyFormApp;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int Main(array<System::String^>^ args)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew CameraForm());
	return 0;
}