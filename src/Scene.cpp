#include "Scene.h"

static void colormapRGB(int cmap, float t, float rgb[3])
{
    t = std::clamp(t, 0.0f, 1.0f);

    auto lerp3 = [](const float a[3], const float b[3], float k, float out[3]) {
        out[0] = a[0] + (b[0] - a[0]) * k;
        out[1] = a[1] + (b[1] - a[1]) * k;
        out[2] = a[2] + (b[2] - a[2]) * k;
    };

    if (cmap == 0) // Viridis
    {
        const float c0[3] = {0.267f, 0.005f, 0.329f};
        const float c1[3] = {0.190f, 0.407f, 0.556f};
        const float c2[3] = {0.208f, 0.718f, 0.472f};
        const float c3[3] = {0.993f, 0.906f, 0.144f};
        if (t < 0.33f)      lerp3(c0, c1, t / 0.33f, rgb);
        else if (t < 0.66f) lerp3(c1, c2, (t - 0.33f) / 0.33f, rgb);
        else                lerp3(c2, c3, (t - 0.66f) / 0.34f, rgb);
    }
    else if (cmap == 1) // Plasma
    {
        const float c0[3] = {0.050f, 0.030f, 0.528f};
        const float c1[3] = {0.610f, 0.090f, 0.620f};
        const float c2[3] = {0.930f, 0.475f, 0.326f};
        const float c3[3] = {0.940f, 0.975f, 0.131f};
        if (t < 0.33f)      lerp3(c0, c1, t / 0.33f, rgb);
        else if (t < 0.66f) lerp3(c1, c2, (t - 0.33f) / 0.33f, rgb);
        else                lerp3(c2, c3, (t - 0.66f) / 0.34f, rgb);
    }    
    else if (cmap == 2) // Arcoiris
    {
        const float c0[3] = {0.189f, 0.072f, 0.232f};
        const float c1[3] = {0.114f, 0.624f, 0.847f};
        const float c2[3] = {0.369f, 0.847f, 0.353f};
        const float c3[3] = {0.961f, 0.788f, 0.125f};
        const float c4[3] = {0.847f, 0.153f, 0.114f};
        if (t < 0.25f)      lerp3(c0, c1, t / 0.25f, rgb);
        else if (t < 0.50f) lerp3(c1, c2, (t - 0.25f) / 0.25f, rgb);
        else if (t < 0.75f) lerp3(c2, c3, (t - 0.50f) / 0.25f, rgb);
        else                lerp3(c3, c4, (t - 0.75f) / 0.25f, rgb);
    }
    else if (cmap == 3) // Frío-cálido (divergente)
    {
        const float c0[3] = {0.230f, 0.299f, 0.754f};
        const float c1[3] = {0.865f, 0.865f, 0.865f};
        const float c2[3] = {0.706f, 0.016f, 0.150f};
        if (t < 0.5f) lerp3(c0, c1, t * 2.0f, rgb);
        else          lerp3(c1, c2, (t - 0.5f) * 2.0f, rgb);
    }
    else // Escala de grises
    {
        rgb[0] = t;
        rgb[1] = t;
        rgb[2] = t;
    }
}

// Dibuja una barra de color con el rango [lo, hi]

static void drawLegend(int cmap)
{

    ImDrawList* dl = ImGui::GetWindowDrawList();

    ImVec2 p = ImGui::GetCursorScreenPos();

    float w = ImGui::GetContentRegionAvail().x;

    float h = 14.0f;

    const int seg = 64;

    for (int k = 0; k < seg; ++k)

    {

    float rgb[3];

    colormapRGB(cmap, (k + 0.5f) / seg, rgb);

    dl->AddRectFilled(ImVec2(p.x + w * k / seg, p.y), ImVec2(p.x + w * (k + 1) / seg + 1.0f, p.y + h),

    IM_COL32((int)(rgb[0] * 255), (int)(rgb[1] * 255), (int)(rgb[2] * 255), 255));

    }

    ImGui::Dummy(ImVec2(w, h));

}

void Scene::mouseCallback(GLFWwindow *window, int button, int action, int mods)
{
    ImGuiIO& io = ImGui::GetIO();
    if (io.WantCaptureMouse) return; // Si el usuario hace clic en ImGui, no muevas la cámara

    Scene* scene = static_cast<Scene*>(glfwGetWindowUserPointer(window));
    if (!scene) return;

    Scene* instance = static_cast<Scene*>(glfwGetWindowUserPointer(window));
    mods = 0;
    if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double currX,currY = mods;
        glfwGetCursorPos(window,&currX,&currY);
        instance->m_last = glm::vec2((float)currX,(float)currY);
        instance->m_cameraMovement = true;
    }   
    if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
    {
        instance->m_cameraMovement = false;
    }
    
}

void Scene::init()
{
    // Inicializa ventana 
    m_window = new WindowGL();
    glfwSetWindowUserPointer(m_window->getWindow(), this);
    glfwSetMouseButtonCallback(m_window->getWindow(),Scene::mouseCallback);
  
    // Inicializa ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(m_window->getWindow(), true);
    ImGui_ImplOpenGL3_Init("#version 410");

    // Inicializa shader de ejes 
    ShaderProgram* axesShader = new ShaderProgram("shaders/axes_vertex_shader.glsl", "shaders/axes_frag_shader.glsl");
    m_shaderPrograms.push_back(axesShader);

    // Inicializa shader de malla
    ShaderProgram* m_shaderProgram = new ShaderProgram("shaders/vertex_shader.glsl", "shaders/frag_shader.glsl");
    m_shaderPrograms.push_back(m_shaderProgram);

    // Inicializa shader del campo escalar
    ShaderProgram* scalarShader = new ShaderProgram("shaders/scalar_vertex_shader.glsl", "shaders/scalar_frag_shader.glsl");
    m_shaderPrograms.push_back(scalarShader);

    // Inicializa shader del campo vectorial
    ShaderProgram* vectorShader = new ShaderProgram("shaders/vector_vertex_shader.glsl", "shaders/vector_frag_shader.glsl");
    m_shaderPrograms.push_back(vectorShader);
    
    // Carga modelo de ejes
    Model* axes = new Axes(axesShader, 1.5f);
    m_models.push_back(axes);    
    
    // Carga modelo de la funcion en una malla
    // 0: Ondas radiales
    Grid* grid = new Grid(m_shaderProgram, 1000, 1000, 0.2f, 1.0f, 0);
    m_models.push_back(grid);
    
    // Carga modelo del campo escalar
    ScalarField* scalarField = new ScalarField(scalarShader, grid, 512, 512);

    // Carga modelo del campo vectorial
    VectorField* vectorField = new VectorField(vectorShader, grid, 20);

    // 1: Olas de mar
    grid = new Grid(m_shaderProgram, 1000, 1000, 0.1f, 1.5f, 1);
    m_models.push_back(grid);
    // 2: Himmelblau 
    grid = new Grid(m_shaderProgram, 1000, 1000, 0.3f, 2.0f, 2);
    m_models.push_back(grid);
    // 3: Silla Gaussiana
    grid = new Grid(m_shaderProgram, 1000, 1000, 0.7f, 1.0f, 3);
    m_models.push_back(grid);
    // 4: Onda Senoidal
    grid = new Grid(m_shaderProgram, 1000, 1000, 0.3f, 2.0f, 4);
    m_models.push_back(grid);
    m_models.push_back(scalarField);
    m_models.push_back(vectorField);

    // Posicion de la camara, centro de atencion y vector perpendicular de la camara
    m_camera = new OrbitCamera(glm::vec3(2.0f,1.2f,2.0f), glm::vec3(0.0f,0.0f,0.0f), glm::vec3(0.0,1.0,0.0));
    // Matriz de vista
    m_view =  m_camera->getMatrix();
    
    // Tamanio del buffer de la ventana
    int height, width;
    glfwGetFramebufferSize(m_window->getWindow(), &width, &height);
    // Escala de contenido de la ventana
    float contentScaleX, contentScaleY;
    glfwGetWindowContentScale(m_window->getWindow(), &contentScaleX, &contentScaleY);
    // Ajustan la visualizacion de la interfaz de usuario
    m_uiWidth = 320.0f;
    m_panelWidth = (int)(m_uiWidth * contentScaleX);
    float viewPortWidth = (float)(width - m_panelWidth);
    float viewPortHeight = (float)height;
    m_viewPortWidth = (int)viewPortWidth;
    m_viewPortHeight = (int)viewPortHeight;
    // Matriz de proyeccion
    m_projection = glm::perspective(glm::radians(45.0f), viewPortWidth/viewPortHeight, 0.1f, 100.0f);
}

void Scene::render()
{
    // Modelo de ejes
    Model* axes = m_models[0];    
    // Modelo de malla activo
    Model* activeModel = m_models[1]; 
    // Modelo de campo escalar
    ScalarField* scalarFieldModel = static_cast<ScalarField*>(m_models[6]); 
    // Modelo de campo vectorial
    VectorField* vectorFieldModel = static_cast<VectorField*>(m_models[7]); 
    // Eje de rotacion del modelo
    glm::vec3 rotationAxis(0.0f);
    // Primitiva seleccionada para pintar modelo (0:triangulos, 1:lineas, 2:puntos)
    int primitiveSelect = 0;
    // Primitiva para pintar modelo (default: triangulos)
    int renderMode = GL_TRIANGLES;
    // Modelo seleccionado
    int modelSelect = 0;
    // Estado de la impresion de informacion del modelo
    bool printInfo = false; 
    
    // Variables de control de visualizacion
    bool showGrid = true;
    bool showScalarField = true;
    bool showVectorField = true;
    bool showContours = true;
    float numIsolines = 12.0f;

    // Parametros de la malla
    int gridWidth = 1000;
    int gridDepth = 1000;
    float gridScaleY = 0.1f;
    float gridDomain = 20.0f;
    bool showStartupPopup = true;

    // Parametros del campo vectorial
    int arrowsPerAxis = vectorFieldModel->getArrowsPerAxis();
    float scaleFactor = vectorFieldModel->getScaleFactor();
    int glyphMode = vectorFieldModel->getMode();
    int colorMap = vectorFieldModel->getColorMap();

    // Nombres de los modelos 
    const char* modelNames[] = {"Onda radial", "Olas de mar", "Himmelblau", "Silla Gaussiana", "Onda Senoidal"};
    // Formulas de cada funcion
    const char* modelFormulas[] = {
    "f(x, z) = sin(sqrt(x² + z²))",
    "f(x, z) = sin(x) * cos(z)",
    "f(x, z) = (x² + z - 11)² + (x + z² - 7)²",
    "f(x, z) = (x² - z²) * exp(-(x² + z²))",
    "f(x, z) = sin(x + z)" };
    // Mapas de color
    const char* colorMapNames[] = { "Viridis", "Plasma", "Arcoíris", "Frio - Calido", "Escala de grises" };

    // Prueba de profundidad
    glEnable(GL_DEPTH_TEST); 
    // Culling de caras traseras
    glCullFace(GL_BACK);     
    // Las caras frontales con vertices en sentido antihorario
    glFrontFace(GL_CCW);     
                
    m_cameraMovement = false;    

    while(!glfwWindowShouldClose(m_window->getWindow()))
    {
        // Inicializa ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Configuracion del panel de la interfaz
        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(ImVec2(m_uiWidth, viewport->WorkSize.y));

        ImGuiWindowFlags windowFlags = 0;
        windowFlags |= ImGuiWindowFlags_NoTitleBar;
        windowFlags |= ImGuiWindowFlags_NoCollapse;
        windowFlags |= ImGuiWindowFlags_NoResize;
        windowFlags |= ImGuiWindowFlags_NoMove;
        windowFlags |= ImGuiWindowFlags_NoBringToFrontOnFocus;
        
        ImGui::Begin("Panel de control", nullptr, windowFlags);
        ImGui::Text("Panel de herramientas");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::Text("Modelo:");
        ImGui::SameLine();
        if (ImGui::Combo("##Modelo", &modelSelect, modelNames, IM_ARRAYSIZE(modelNames)))
        {
            activeModel = m_models[modelSelect + 1];
            Grid* newGrid = static_cast<Grid*>(activeModel);
            scalarFieldModel->setGrid(newGrid);
            vectorFieldModel->setGrid(newGrid);
            showGrid = true;
            printInfo = true;
        }
        ImGui::Separator();

        ImGui::TextDisabled("%s", modelFormulas[modelSelect]);

        // Parametros de la malla (dominio y resolucion)
        ImGui::Text("Parámetros de la malla:");

        bool applyChanges = false;

        // Atajos de teclado (+/- para resolucion, ↑/↓ para dominio)
        if (!ImGui::GetIO().WantTextInput)
        {
            if (ImGui::IsKeyPressed(ImGuiKey_Equal) || ImGui::IsKeyPressed(ImGuiKey_KeypadAdd))
            {
                gridWidth += 50;
                gridDepth += 50;
                applyChanges = true;
            }
            else if (ImGui::IsKeyPressed(ImGuiKey_Minus) || ImGui::IsKeyPressed(ImGuiKey_KeypadSubtract))
            {
                gridWidth -= 50;
                gridDepth -= 50;
                applyChanges = true;
            }
            if (ImGui::IsKeyPressed(ImGuiKey_UpArrow))
            {
                gridDomain += 2.0f;
                applyChanges = true;
            }
            else if (ImGui::IsKeyPressed(ImGuiKey_DownArrow))
            {
                gridDomain -= 2.0f;
                applyChanges = true;
            }
        }

        ImGui::InputInt("Ancho", &gridWidth, 10, 100, ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::InputInt("Largo", &gridDepth, 10, 100, ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::InputFloat("Escala Y", &gridScaleY, 0.05f, 0.1f, "%.2f", ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::InputFloat("Dominio", &gridDomain, 0.5f, 2.0f, "%.2f", ImGuiInputTextFlags_EnterReturnsTrue);

        // Validar rangos
        if (gridWidth < 50) gridWidth = 50;
        if (gridWidth > 2000) gridWidth = 2000;
        if (gridDepth < 50) gridDepth = 50;
        if (gridDepth > 2000) gridDepth = 2000;
        if (gridScaleY < 0.01f) gridScaleY = 0.01f;
        if (gridScaleY > 5.0f) gridScaleY = 5.0f;
        if (gridDomain < 0.1f) gridDomain = 0.1f;

        if (ImGui::Button("Aplicar cambios a malla") || applyChanges)
        {
            Grid* activeGrid = static_cast<Grid*>(activeModel);
            activeGrid->reconfigure(gridWidth, gridDepth, gridScaleY, gridDomain);

            scalarFieldModel->setGrid(activeGrid);
            vectorFieldModel->setGrid(activeGrid);
            printInfo = true;
        }
        ImGui::Separator();

        // Opciones de visualizacion
        ImGui::Text("Visualización:");
        ImGui::Checkbox("Mostrar malla", &showGrid);
        ImGui::Checkbox("Mostrar campo escalar", &showScalarField);

        if (showScalarField)
        {
            ImGui::Indent();
            if (ImGui::Checkbox("Mostrar contornos", &showContours))
            {
                scalarFieldModel->setShowContours(showContours);
            }
            if (ImGui::SliderFloat("Isolíneas", &numIsolines, 2.0f, 30.0f, "%.0f"))
            {
                scalarFieldModel->setNumIsolines(numIsolines);
            }
            ImGui::Unindent();
        }
        
        ImGui::Checkbox("Mostrar campo vectorial", &showVectorField);

        if (showVectorField)
        {
            ImGui::Indent();
            ImGui::Text("Tipo:");
            bool modeChanged = false;
            modeChanged |= ImGui::RadioButton("Glyph Líneas", &glyphMode, 0);
            ImGui::SameLine();
            modeChanged |= ImGui::RadioButton("Glyph Flechas", &glyphMode, 1);

            if (modeChanged)
            {
                vectorFieldModel->setMode(glyphMode);
            }
            if (ImGui::SliderInt("Flechas \npor eje", &arrowsPerAxis, 5, 35))
            {
                vectorFieldModel->setStep(arrowsPerAxis);
            }
            if (ImGui::SliderFloat("Tamaño \nde flechas", &scaleFactor, 0.25f, 0.90f, "%.2f"))
            {
                vectorFieldModel->setArrowScale(scaleFactor);
            }
            if (ImGui::Combo("Mapa de \ncolores", &colorMap, colorMapNames, IM_ARRAYSIZE(colorMapNames)))
            {
                vectorFieldModel->setColorMap(colorMap);
            }
            drawLegend(colorMap);
            ImGui::Unindent();
        }
        ImGui::Separator();

        ImGui::Text("Modo de dibujo:");
        if(ImGui::RadioButton("Triángulos", &primitiveSelect, 0))
        {
            renderMode = GL_TRIANGLES;
        }
        ImGui::SameLine();
        if(ImGui::RadioButton("Líneas", &primitiveSelect, 0))
        {
            renderMode = GL_LINES;
        }
        ImGui::SameLine();
        if(ImGui::RadioButton("Puntos", &primitiveSelect, 0))
        {
            renderMode = GL_POINTS;
        }
        ImGui::Separator();

        ImGui::Text("Modo de dibujo:");
        ImGui::Button("Eje X");        
        if(ImGui::IsItemActive())
        { 
            rotationAxis.x = 1.0f;
        } else if(ImGui::IsItemDeactivated())
        {
            rotationAxis.x = 0.0f;
        }
        ImGui::Button("Eje Y");
        if(ImGui::IsItemActive())
        { 
            rotationAxis.y = 1.0f;
        } else if(ImGui::IsItemDeactivated())
        {
            rotationAxis.y = 0.0f;
        }
        ImGui::Button("Eje Z");
        if(ImGui::IsItemActive())
        { 
            rotationAxis.z = 1.0f;
        } else if(ImGui::IsItemDeactivated())
        {
            rotationAxis.z = 0.0f;
        }
        ImGui::End();     
        
        // Modal de seleccion inicial de funcion
        if (showStartupPopup)
        {
            ImGui::OpenPopup("Seleccionar funcion");
        }

        ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

        if (ImGui::BeginPopupModal("Seleccionar funcion", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove))
        {
            ImGui::Text("Selecciona la funcion para iniciar:");
            ImGui::Separator();
            ImGui::Spacing();

            int numModels = IM_ARRAYSIZE(modelNames);
            for (int i = 0; i < numModels; ++i)
            {
                if (ImGui::Selectable(modelNames[i], false, 0, ImVec2(260, 0)))
                {
                    modelSelect = i;
                    activeModel = m_models[modelSelect + 1];

                    Grid* newGrid = static_cast<Grid*>(activeModel);
                    scalarFieldModel->setGrid(newGrid);
                    vectorFieldModel->setGrid(newGrid);
                    printInfo = true;

                    showStartupPopup = false;
                    ImGui::CloseCurrentPopup();
                }

                // Formula justo debajo de cada opcion
                ImGui::Indent(12.0f);
                ImGui::TextDisabled("%s", modelFormulas[i]);
                ImGui::Unindent(12.0f);
                ImGui::Spacing();
            }

            ImGui::EndPopup();
        }
        
        // Atajos de teclado globales
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        if(!io.WantCaptureKeyboard)
        {
            // Cierra aplicacion
            if(glfwGetKey(m_window->getWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(m_window->getWindow(), true);
            // Reinicia la posicion de la camara
            if(glfwGetKey(m_window->getWindow(), GLFW_KEY_ENTER) == GLFW_PRESS)
            {
                delete m_camera;
                m_camera = new OrbitCamera(glm::vec3(2.0f,1.2f,2.0f), glm::vec3(0.0f,0.0f,0.0f), glm::vec3(0.0,1.0,0.0));        
            }
                
            // Seleccion de un modelo con las teclas 1-6 
            for(int i = 0; i < 5; ++i) 
            {
                if(glfwGetKey(m_window->getWindow(), GLFW_KEY_1 + i) == GLFW_PRESS && activeModel != m_models[i+1]) 
                {
                    activeModel = m_models[i+1];
                    Grid* newGrid = static_cast<Grid*>(activeModel);
                    scalarFieldModel->setGrid(newGrid);
                    vectorFieldModel->setGrid(newGrid);
                    showGrid = true;
                    printInfo = true;
                }
            }

            // Seleccion de tipo de primitiva con las teclas (P:puntos, L:lineas, T:triangulos)
            if(glfwGetKey(m_window->getWindow(), GLFW_KEY_P) == GLFW_PRESS) renderMode = GL_POINTS;
            if(glfwGetKey(m_window->getWindow(), GLFW_KEY_L) == GLFW_PRESS) renderMode = GL_LINES;
            if(glfwGetKey(m_window->getWindow(), GLFW_KEY_T) == GLFW_PRESS) renderMode = GL_TRIANGLES;
                         
            // Rotar modelo obj manteniendo las teclas X, Y o Z
            if(glfwGetKey(m_window->getWindow(), GLFW_KEY_X) == GLFW_PRESS)
            { 
                rotationAxis.x = 1.0f;
            } else {
                rotationAxis.x = 0.0f;
            }
            if(glfwGetKey(m_window->getWindow(), GLFW_KEY_Y) == GLFW_PRESS)
            { 
                rotationAxis.y = 1.0f;
            } else {
                rotationAxis.y = 0.0f;
            }
            if(glfwGetKey(m_window->getWindow(), GLFW_KEY_Z) == GLFW_PRESS)
            { 
                rotationAxis.z = 1.0f;
            } else {
                rotationAxis.z = 0.0f;
            }
        }

        // Limita la ventana de renderizado junto al panel de la interfaz de usuario
        glViewport(m_panelWidth, 0, m_viewPortWidth, m_viewPortHeight);

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Dibuja los modelos
        axes->renderModel(m_view, m_projection, GL_LINES, printInfo); 

        if (showGrid)
            activeModel->renderModel(m_view, m_projection, renderMode, printInfo);

        if (showScalarField)
            scalarFieldModel->renderModel(m_view, m_projection, GL_TRIANGLES, printInfo);

        if (showVectorField)
            vectorFieldModel->renderModel(m_view, m_projection, GL_LINES, printInfo);
        
        // Actualiza los modelos
        axes->updateModel(0.7f, glm::vec3(0.0f));  
        activeModel->updateModel(0.7f, rotationAxis);
        scalarFieldModel->updateModel(0.7f, rotationAxis);
        vectorFieldModel->updateModel(0.7f, rotationAxis);                

        // Actualiza camara
        if(m_cameraMovement)
        {
            double currX,currY = 0;
            glfwGetCursorPos(m_window->getWindow(), &currX, &currY);
            m_current = glm::vec2((float)currX, (float)currY);
            m_camera->rotate(m_last, m_current);
            m_camera->setPos(m_last, m_current);
        }
        m_view = m_camera->getMatrix();

        glViewport(0, 0, m_panelWidth + m_viewPortWidth, m_viewPortHeight);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(m_window->getWindow());
        glfwPollEvents();
        
        printInfo = false;
    }
}