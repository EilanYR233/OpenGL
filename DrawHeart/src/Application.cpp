#include <windows.h>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <malloc.h>

#include "Renderer.h"

#include "VertexBuffer.h"
#include "VertexBufferLayout.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "shader.h"
#include "Texture.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

/*
struct ShaderProgramSource
{
	std::string VertexSource;
	std::string FragmentSource;
};

static ShaderProgramSource ParseShader(const std::string& filepath)
{
	std::ifstream stream(filepath);
	if (!stream.is_open())
	{
		std::cout << "[Shader] 打不开文件: " << filepath << std::endl;
		return { "", "" };
	}

	enum class ShaderType
	{
		NONE = -1, VERTEX = 0, FRAGMENT = 1
	};

	std::string line;
	std::stringstream ss[2];
	ShaderType type = ShaderType::NONE;
	while (getline(stream, line))
	{
		if (line.find("#shader") != std::string::npos)
		{
			if (line.find("vertex") != std::string::npos)
				type = ShaderType::VERTEX;
			else if (line.find("fragment") != std::string::npos)
				type = ShaderType::FRAGMENT;
		}
		else if(type != ShaderType::NONE)
		{
			ss[(int)type] << line << '\n';
		}
	}

	return { ss[0].str(), ss[1].str() };
}

static unsigned int CompileShader(unsigned int type, const std::string& source)
{
	unsigned int id = glCreateShader(type);
	const char* src = source.c_str();
	GLCall(glShaderSource(id, 1, &src, nullptr));
	GLCall(glCompileShader(id));

	int result;
	glGetShaderiv(id, GL_COMPILE_STATUS, &result);
	if (result == GL_FALSE)
	{
		int length;
		glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
		//在栈上分配
        
#pragma warning(suppress: 6255)
		char* message = (char*)alloca(length * sizeof(char));
		glGetShaderInfoLog(id, length, &length, message);
		std::cout << "Failed to compile "<< (type == GL_VERTEX_SHADER ? "vertex" : "fragment") << "shader!" << 
			std::endl;
		std::cout << message << std::endl;
		glDeleteShader(id);
		return 0;
	}
	return id;
}

static unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader )
{
	unsigned int program = glCreateProgram();
	unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
	unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShader);
	if (vs == 0 || fs == 0) return 0;

	GLCall(glAttachShader(program, vs));

	GLCall(glAttachShader(program, fs));
	GLCall(glLinkProgram(program));

	int success;
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success) {
		char log[1024];
		glGetProgramInfoLog(program, 1024, nullptr, log);
		std::cout << "[Link Error] " << log << std::endl;
	}

	GLCall(glDeleteShader(vs));
	GLCall(glDeleteShader(fs));


	return program;
}
*/

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}


int main(void)
{
	GLFWwindow* window;

	glfwSetErrorCallback([](int code, const char* desc) {
		std::cout << "[GLFW Error] " << code << ": " << desc << std::endl;
		});

	/* Initialize the library */
	if (!glfwInit())
		return -1;

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	/* Create a windowed mode window and its OpenGL context */
	glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
	window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
	if (!window)
	{
		glfwTerminate();
		return -1;
	}

	/* Make the window's context current */
	glfwMakeContextCurrent(window);

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	glfwSwapInterval(1);

	if (glewInit() != GLEW_OK)
		std::cout << "Error!" << std::endl;

	std::cout << glGetString( GL_VERSION ) << std::endl;

	{
		float positions[] = {
		   -1.0f, -1.0f, 0.0f, 0.0f,
			1.0f, -1.0f, 1.0f, 0.0f,
		   -1.0f,  1.0f, 0.0f, 1.0f,
			1.0f,  1.0f, 1.0f, 1.0f
		};

		unsigned int indices[] = {
			0, 1, 2,
			2, 1, 3 
		};

		GLCall(glEnable(GL_BLEND));
		GLCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

		//unsigned int vao;
		//GLCall(glGenVertexArrays(1, &vao));
		//GLCall(glBindVertexArray(vao));

		VertexArray va;
		VertexBuffer vb(positions, 4 * 4 * sizeof(float));
		VertexBufferLayout layout;
		layout.Push<float>(2);
		layout.Push<float>(2);
		va.AddBuffer(vb,layout);
		
		//unsigned int buffer;
		//GLCall(glGenBuffers(1, &buffer));
		//GLCall(glBindBuffer(GL_ARRAY_BUFFER, buffer));
		//GLCall(glBufferData(GL_ARRAY_BUFFER, 4 * 2 * sizeof(float), positions, GL_STATIC_DRAW));

		//GLCall(glEnableVertexAttribArray(0));
		//GLCall(glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, 0));

		IndexBuffer ib(indices, 6);
		//unsigned int ibo;
		//GLCall(glGenBuffers(1, &ibo));
		//GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo));
		//GLCall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(unsigned int), indices, GL_STATIC_DRAW));
		
		int width = 0, height = 0;
		
		Shader shader("res/shaders/Basic.shader");
		shader.Bind();

		//ShaderProgramSource source = ParseShader("res/shaders/Basic.shader");
		//std::cout << "VERTEX" << std::endl;
		//std::cout << source.VertexSource << std::endl;
		//std::cout << "FRAGMENT" << std::endl;
		//std::cout << source.FragmentSource<< std::endl;

		/*
		if (source.VertexSource.empty() || source.FragmentSource.empty())
		{
			std::cout << "[Shader] 源码为空，停止。" << std::endl;
			std::cin.get();   // 卡住，让你看清控制台
			return -1;
		}
		*/

		//unsigned int shader = CreateShader(source.VertexSource, source.FragmentSource);
		//GLCall(glUseProgram(shader));

		//GLCall(int colorLocation = glGetUniformLocation(shader, "u_Color"));
		//GLCall(int resolutionLocation = glGetUniformLocation(shader, "u_Resolution"));
		//GLCall(int timeLocation = glGetUniformLocation(shader, "u_Time"));
		//ASSERT(timeLocation != -1);
		//ASSERT(location != -1);
		//ASSERT(resolutionLocation != -1);

		glm::mat4 proj = glm::mat4(1.0f);// 初始化成单位矩阵，别留垃圾

		//shader.SetUniform4f("u_Color", 0.2f, 0.3f, 0.8f, 1.0f); //被循环里的 t 每帧覆盖，白写。
		// shader.SetUniformMat4f("u_MVP", proj);  // 这行删掉，循环里会传
		

		Texture texture("res/textures/texture.png");
		texture.Bind();
		shader.SetUniform1i("u_Texture", 0);

		va.Unbind();
		vb.Unbind();
		ib.Unbind();
		shader.Unbind();
		//GLCall(glUseProgram(0));
		//GLCall(glBindVertexArray(0));
		//GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
		//GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));

		Renderer renderer;

		//int fbW, fbH;
		//glfwGetFramebufferSize(window, &fbW, &fbH);
		//GLCall(glViewport(0, 0, fbW, fbH));

		GLCall(glClearColor(0.1f, 0.1f, 0.12f, 1.0f));
		
		const char* glsl_version = "#version 130";
		ImGui::CreateContext();
		ImGui_ImplGlfw_InitForOpenGL(window, true);
#ifdef __EMSCRIPTEN__
		ImGui_ImplGlfw_InstallEmscriptenCallbacks(window, "#canvas");
#endif
		ImGui_ImplOpenGL3_Init(glsl_version);
		
		ImGui::StyleColorsDark();
		
		ImGuiIO& io = ImGui::GetIO(); (void)io;

		//bool show_demo_window = true;
		//bool show_another_window = false;
		//ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

		glm::vec3 translationA(0, 0, 0);
		glm::vec3 translationB(0.5, 0, 0);

		/* Loop until the user closes the window */
		while (!glfwWindowShouldClose(window))
		{
			/* Render here */
			//GLCall(glClear(GL_COLOR_BUFFER_BIT));
			renderer.Clear();

			ImGui_ImplOpenGL3_NewFrame();
			ImGui_ImplGlfw_NewFrame();
			ImGui::NewFrame();

			/*  □ clearColor 设了吗
				□ viewport 设了吗
				□ useProgram 了吗
				□ uniform location 检查了吗
				□ bindVAO 了吗
				□ draw 参数对吗
			*/

			glfwGetFramebufferSize(window, &width, &height);
			float aspect = (float)width / (float)height;

			// 投影和视图矩阵提前算好，两个方块共用
			glm::mat4 proj = glm::ortho(-aspect, aspect, -1.0f, 1.0f, -1.0f, 1.0f);
			glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0));
			glViewport(0, 0, width, height);

			// 抽出来的画方块函数
			auto drawQuad = [&](const glm::vec3& pos) {
				glm::mat4 model = glm::translate(glm::mat4(1.0f), pos);
				glm::mat4 mvp = proj * view * model;

				shader.Bind();
				shader.SetUniformMat4f("u_MVP", mvp);
				shader.SetUniform1f("u_Time", (float)glfwGetTime());
				shader.SetUniform2f("u_Resolution", (float)width, (float)height);

				float t = (float)(sin(glfwGetTime() * 2.0) * 0.5 + 0.5);
				shader.SetUniform4f("u_Color", t, 1.0f - t, 1.0f, 1.0f);

				renderer.Draw(va, ib, shader);
				};

				// 调用两次，画出两个方块
			drawQuad(translationA);
			drawQuad(translationB);

			/*
			{
				proj = glm::ortho(-aspect, aspect, -1.0f, 1.0f, -1.0f, 1.0f); // 这个是投影矩阵，CPU干的活
				glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0));// 这个是视图矩阵，CPU干的活
				glm::mat4 model = glm::translate(glm::mat4(1.0f), translationA);// 这个是模型矩阵，CPU干的活
				shader.Bind();
				glm::mat4 mvp = proj * view * model; // 这个是MVP矩阵，CPU干的活，从右到左依次乘，先模型矩阵，再视图矩阵，最后投影矩阵
				//glm::vec4 vp = glm::vec4(-1.0f, 1.0f, -1.0f, 1.0f);  // 这个是裁剪空间的范围，CPU干的活
				//glm::vec4 clip = proj * vp; //CPU干的活，下一行才是GPU干的活，重复了
				shader.SetUniformMat4f("u_MVP", mvp); // 这个是MVP矩阵，GPU干的活

				shader.SetUniform1f("u_Time", (float)glfwGetTime());
				shader.SetUniform2f("u_Resolution", (float)width, (float)height);

				float t = (float)(sin(glfwGetTime() * 2.0) * 0.5 + 0.5);
				shader.SetUniform4f("u_Color", t, 1.0f - t, 1.0f, 1.0f);
			}
			*/
			
			
			//GLCall(glBindVertexArray(vao));
			//GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo));
			//va.Bind();
			//ib.Bind();
			//GLCall(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr));
			//renderer.Draw(va, ib, shader);

			{
				//static float f = 0.0f;
				//static int counter = 0;

				if (ImGui::Begin("Debug"))
				{                          // Create a window called "Hello, world!" and append into it.

					//ImGui::Text("This is some useful text.");               // Display some text (you can use format strings too)
					//ImGui::Checkbox("Demo Window", &show_demo_window);      // Edit bools storing our window open/close state
					//ImGui::Checkbox("Another Window", &show_another_window);
					//ImGui::ShowDemoWindow(&show_demo_window);

					ImGui::SliderFloat3("Translation A", &translationA.x, -1.0f, 1.0f);            // Edit 1 float using a slider from 0.0f to 1.0f
					ImGui::SliderFloat3("Translation B", &translationB.x, -1.0f, 1.0f);            // Edit 1 float using a slider from 0.0f to 1.0f
					//ImGui::ColorEdit3("clear color", (float*)&clear_color); // Edit 3 floats representing a color
					//GLCall(glClearColor(clear_color.x, clear_color.y, clear_color.z, 1.0f));

					/*
					if (ImGui::Button("Button"))                            // Buttons return true when clicked (most widgets return true when edited/activated)
						counter++;
					ImGui::SameLine();
					ImGui::Text("counter = %d", counter);
					*/

					ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
				}
				ImGui::End();
			}

			ImGui::Render();
			ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());


			/* Swap front and back buffers */
			glfwSwapBuffers(window);

			/* Poll for and process events */
			glfwPollEvents();
		}

		//GLCall(glDeleteProgram(shader));
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	glfwTerminate();
	return 0;
}