#include <iostream>

#include "Engine/Application.h"
#include "Engine/Timer.h"
#include "RayTracer/Renderer.h"

class ExampleLayer : public RayTracer::Layer
{
public:
	virtual void OnUIRender() override
	{
		ImGui::Begin("Settings");
		ImGui::Text("Last render: %.3fms", m_LastRenderTime);

		ImGui::SliderFloat("Light Direction X", &Renderer::LightDirectionX, -1.0f, 1.0f);
		ImGui::SliderFloat("Light Direction Y", &Renderer::LightDirectionY, -1.0f, 1.0f);
		ImGui::SliderFloat("Light Direction Z", &Renderer::LightDirectionZ, -1.0f, 1.0f);

		if (ImGui::Button("Render"))
		{
			Render();
		}
		ImGui::End();

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		ImGui::Begin("Viewport");

		m_ViewportWidth = ImGui::GetContentRegionAvail().x;
		m_ViewportHeight = ImGui::GetContentRegionAvail().y;

		auto image = m_Renderer.GetFinalImage();
		if (image)
			ImGui::Image(image->GetDescriptorSet(), { static_cast<float>(image->GetWidth()), static_cast<float>(image->GetHeight()) },
				ImVec2(0, 1), ImVec2(1, 0));

		ImGui::End();
		ImGui::PopStyleVar();
	}

	void Render()
	{
		RayTracer::Timer timer;

		m_Renderer.OnResize(m_ViewportWidth, m_ViewportHeight);
		m_Renderer.Render();

		m_LastRenderTime = timer.ElapsedMillis();
	}
private:
	Renderer m_Renderer;
	uint32_t m_ViewportWidth = 0, m_ViewportHeight = 0;

	float m_LastRenderTime = 0.0f;
};

int main(int argc, char** argv) {
    while (RayTracer::Application::IsRunning) {
        RayTracer::Application* app = new RayTracer::Application(RayTracer::ApplicationSpecification());
    	app->PushLayer<ExampleLayer>();
        app->Run();
        delete app;
    }
}