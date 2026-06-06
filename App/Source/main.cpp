/* ----- Standard Required Modules ----- */
#include <iostream>

/* ----- Custom Required Modules ----- */
#include "Application.h"

/* ----- Namespace Implementation ----- */

int main() {
	// Create app;
	ImApp::ImApplication app;

	// Register Callbacks
	app.SetDrawMenuCallback([]() {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("New"))
            {
                // TODO: New action
            }

            if (ImGui::MenuItem("Open"))
            {
                // TODO: Open action
            }

            if (ImGui::MenuItem("Save"))
            {
                // TODO: Save action
            }

            ImGui::Separator();

            if (ImGui::MenuItem("Exit"))
            {
                ImApp::ImApplication::Get().Close();
            }

            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Edit"))
        {
            if (ImGui::MenuItem("Undo"))
            {
                // TODO
            }

            if (ImGui::MenuItem("Redo"))
            {
                // TODO
            }

            ImGui::Separator();

            if (ImGui::MenuItem("Settings"))
            {
                // TODO
            }

            ImGui::EndMenu();
        }
	});

	app.SetDrawRegionCallback([]() {
        if (ImGui::BeginChild("Testing Region", {0, 0}, ImGuiChildFlags_Borders)) {
            ImGui::Text("Hello from the main UI region");

            static float value = 0.5f;
            ImGui::SliderFloat("Slider", &value, 0.0f, 1.0f);

            static bool toggle = false;
            ImGui::Checkbox("Toggle", &toggle);

            if (ImGui::Button("Press Me"))
            {
                // TODO action
            }

            ImGui::Separator();

            ImGui::Text("Value: %.3f", value);

            ImGui::EndChild();
        }
	});

	app.SetProcessRegistrationCallback([]() {

	});

	// Initialise app;
	Util::ErrorCode err = app.Init("Deep Neural Network - Test Bench - C++");
	if (err != SUCCESS)
		Util::Logger::Error(Util::UNPACK_ERROR(err));

	// Start running thread;
	err = app.Run();
	if (err != SUCCESS)
		Util::Logger::Error(Util::UNPACK_ERROR(err));

	// Clean Up;
	app.Stop();
	return 0;
}