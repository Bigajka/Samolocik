#pragma once

#include <vector>
#include <memory>
#include <cmath>
#include <glm/glm.hpp>
#include "Environment/Mesh.h"
#include "SceneObject.h"
#include "Core/Renderer.h"

class Room
{
public:
    Room()
    {
        cubeMesh = CreateUnitCube();
        BuildRoom();
    }

    void Draw(
        const Renderer& renderer,
        const Shader& shader,
        const glm::mat4& view,
        const glm::mat4& projection,
        const glm::vec3& viewPos
    ) const
    {
        for (const auto& obj : objects)
        {
            renderer.Draw(
                *obj.mesh,
                shader,
                obj.GetModelMatrix(),
                view,
                projection,
                viewPos,
                obj.color,
                obj.texture,
                obj.uvScale
            );
        }
    }

    // Przyda się później do detekcji kolizji (AABB)
    const std::vector<SceneObject>& GetObjects() const { return objects; }

private:
    std::unique_ptr<Mesh> cubeMesh;
    std::vector<SceneObject> objects;

    const glm::vec3 white = { 1.0f, 1.0f, 1.0f };

    Texture texFloor{ "Assets/Textures/floor.jpg" };
    Texture texSofa{ "Assets/Textures/sofa.jpg" };
    Texture texDesk{ "Assets/Textures/desk.jpg" };
    Texture texCoffee{ "Assets/Textures/coffeeTable.jpg" };
    Texture texCatTowerLegs{ "Assets/Textures/catTowerLegs.jpg" };
    Texture texCatTower{ "Assets/Textures/catTower.jpg" };
    Texture texPlant{ "Assets/Textures/plant.jpg" };
    Texture texSoil{ "Assets/Textures/soil.jpg" };
    Texture texPot{ "Assets/Textures/pot.jpg" };
    Texture texWall{ "Assets/Textures/wall.jpg" };

    void AddBox(glm::vec3 pos, glm::vec3 scale, glm::vec3 color, glm::vec3 rot = glm::vec3(0.0f), const Texture* tex = nullptr,
        glm::vec2 uvScale = glm::vec2(1.0f))
    {
        objects.push_back({ cubeMesh.get(), pos, rot, scale, color, tex, uvScale });
    }

    void BuildRoom()
    {
        AddWallsAndFloor();

        // Rozmieszczenie mebli w pokoju (X: -8..8, Y: 0..7, Z: -8..8)
        AddDesk(glm::vec3(0.0f, 0.0f, -6.8f));        // Biurko pod tylną ścianą
        AddChair(glm::vec3(0.0f, 0.0f, -5.4f), 0.0f); 
        AddChair(glm::vec3(-2.55f, 0.0f, -6.8f), -90.0f); 
        AddChair(glm::vec3(2.55f, 0.0f, -6.8f), 90.0f);
        AddSofa(glm::vec3(-6.6f, 0.0f, 1.5f));        // Kanapa pod lewą ścianą
        AddCoffeeTable(glm::vec3(-3.8f, 0.0f, 1.5f)); // Stolik kawowy przed kanapą
        AddChandelier(glm::vec3(0.0f, 7.0f, 0.0f));   // Żyrandol na środku sufitu
        AddPlant(glm::vec3(-6.6f, 0.0f, -1.3f));      // Roślinka przy kanapie
        AddStandingLamp(glm::vec3(-6.6f, 0.0f, 4.3f));// Lampa przy kanapie
        AddCatTree(glm::vec3(4.5f, 0.0f, 4.5f));      // Drapak dla kota (pole manewrowe)
        AddHangingRing(glm::vec3(6.3f, 3.8f, -6.0f), 0.85f, 0.0f); // Kółka pod sufitem
        AddHangingRing(glm::vec3(6.3f, 4.4f, -4.0f), 0.85f, 0.0f);
        AddHangingRing(glm::vec3(6.3f, 5.0f, -2.0f), 0.85f, 0.0f);
        AddHangingRing(glm::vec3(6.3f, 5.6f, -0.0f), 0.85f, 0.0f);  
    }

    void AddWallsAndFloor()
    {
        // Podłoga (Y = 0 to powierzchnia podłogi)
        AddBox({ 0.0f, -0.1f, 0.0f }, { 16.0f, 0.2f, 16.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, &texFloor, { 6.0f, 6.0f });
        // Sufit (wysokość 7.0)
        AddBox({ 0.0f, 7.1f, 0.0f }, { 16.0f, 0.2f, 16.0f }, { 0.90f, 0.90f, 0.90f });
        // Ściany
        AddBox({ 0.0f, 3.5f, -8.1f }, { 16.0f, 7.0f, 0.2f }, white, { 0.0f, 0.0f, 0.0f }, &texWall, { 4.0f, 2.0f }); // tył
        AddBox({ 0.0f, 3.5f,  8.1f }, { 16.0f, 7.0f, 0.2f }, white, { 0.0f, 0.0f, 0.0f }, &texWall, { 4.0f, 2.0f }); // przód
        AddBox({ -8.1f, 3.5f,  0.0f }, { 0.2f, 7.0f, 16.0f }, white, { 0.0f, 0.0f, 0.0f }, &texWall, { 4.0f, 2.0f }); // lewa
        AddBox({ 8.1f, 3.5f,  0.0f }, { 0.2f, 7.0f, 16.0f }, white, { 0.0f, 0.0f, 0.0f }, &texWall, { 4.0f, 2.0f }); // prawa
    }

    void AddDesk(glm::vec3 base)
    {
        AddBox(base + glm::vec3(0.0f, 1.4f, 0.0f), { 3.2f, 0.15f, 1.5f }, white, { 0.0f, 0.0f, 0.0f }, &texDesk, { 2.0f, 1.0f });

        AddBox(base + glm::vec3(-1.45f, 0.7f, -0.6f), { 0.15f, 1.4f, 0.15f }, white, { 0.0f, 0.0f, 0.0f }, &texDesk, { 0.25f, 1.0f });
        AddBox(base + glm::vec3(1.45f, 0.7f, -0.6f), { 0.15f, 1.4f, 0.15f }, white, { 0.0f, 0.0f, 0.0f }, &texDesk, { 0.25f, 1.0f });
        AddBox(base + glm::vec3(-1.45f, 0.7f, 0.6f), { 0.15f, 1.4f, 0.15f }, white, { 0.0f, 0.0f, 0.0f }, &texDesk, { 0.25f, 1.0f });
        AddBox(base + glm::vec3(1.45f, 0.7f, 0.6f), { 0.15f, 1.4f, 0.15f }, white, { 0.0f, 0.0f, 0.0f }, &texDesk, { 0.25f, 1.0f });
    }

    void AddCoffeeTable(glm::vec3 base)
    {
        // Blat
        AddBox(base + glm::vec3(0.0f, 0.8f, 0.0f), { 1.4f, 0.12f, 2.4f }, white, { 0.0f, 0.0f, 0.0f }, &texCoffee, { 1.0f, 1.5f });
        // 4 nogi
        AddBox(base + glm::vec3(-0.58f, 0.4f, -1.05f), { 0.12f, 0.8f, 0.12f }, white, { 0.0f, 0.0f, 0.0f }, &texCoffee, { 0.25f, 1.0f });
        AddBox(base + glm::vec3(0.58f, 0.4f, -1.05f), { 0.12f, 0.8f, 0.12f }, white, { 0.0f, 0.0f, 0.0f }, &texCoffee, { 0.25f, 1.0f });
        AddBox(base + glm::vec3(-0.58f, 0.4f, 1.05f), { 0.12f, 0.8f, 0.12f }, white, { 0.0f, 0.0f, 0.0f }, &texCoffee, { 0.25f, 1.0f });
        AddBox(base + glm::vec3(0.58f, 0.4f, 1.05f), { 0.12f, 0.8f, 0.12f }, white, { 0.0f, 0.0f, 0.0f }, &texCoffee, { 0.25f, 1.0f });
    }

    void AddChair(glm::vec3 base, float rotationY = 0.0f)
    {
        glm::mat4 rotMat = glm::rotate(glm::mat4(1.0f), glm::radians(rotationY), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::vec3 rotVec(0.0f, rotationY, 0.0f);

        auto addPart = [&](glm::vec3 localOffset, glm::vec3 scale, glm::vec2 uvScale = glm::vec2(1.0f))
            {
                glm::vec3 rotatedOffset = glm::vec3(rotMat * glm::vec4(localOffset, 1.0f));
                AddBox(base + rotatedOffset, scale, white, rotVec, &texDesk, uvScale);
            };

        // Siedzisko
        addPart({ 0.0f, 0.85f, 0.0f }, { 0.9f, 0.1f, 0.9f }, { 1.0f, 1.0f });
        // Oparcie
        addPart({ 0.0f, 1.45f, 0.4f }, { 0.9f, 1.1f, 0.1f }, { 1.0f, 1.0f });
        // 4 nogi
        addPart({ -0.38f, 0.42f, -0.38f }, { 0.1f, 0.85f, 0.1f }, { 0.25f, 1.0f });
        addPart({ 0.38f, 0.42f, -0.38f }, { 0.1f, 0.85f, 0.1f }, { 0.25f, 1.0f });
        addPart({ -0.38f, 0.42f,  0.38f }, { 0.1f, 0.85f, 0.1f }, { 0.25f, 1.0f });
        addPart({ 0.38f, 0.42f,  0.38f }, { 0.1f, 0.85f, 0.1f }, { 0.25f, 1.0f });
    }

    void AddSofa(glm::vec3 base)
    {
        // Siedzisko
        AddBox(base + glm::vec3(0.0f, 0.45f, 0.0f), { 1.6f, 0.9f, 4.2f }, white, { 0.0f, 0.0f, 0.0f }, &texSofa, { 2.0f, 2.0f });
        // Oparcie
        AddBox(base + glm::vec3(-0.65f, 1.3f, 0.0f), { 0.3f, 1.0f, 4.2f }, white, { 0.0f, 0.0f, 0.0f }, &texSofa, { 2.0f, 1.0f });
        // Podłokietniki
        AddBox(base + glm::vec3(0.0f, 1.05f, -1.95f), { 1.6f, 0.5f, 0.3f }, white, { 0.0f, 0.0f, 0.0f }, &texSofa, { 1.0f, 1.0f });
        AddBox(base + glm::vec3(0.0f, 1.05f, 1.95f), { 1.6f, 0.5f, 0.3f }, white, { 0.0f, 0.0f, 0.0f }, &texSofa, { 1.0f, 1.0f });
    }

    void AddChandelier(glm::vec3 ceilingPos)
    {
        glm::vec3 metal = { 0.75f, 0.60f, 0.25f }; 
        glm::vec3 bulb = { 1.00f, 0.95f, 0.75f };

        AddBox(ceilingPos + glm::vec3(0.0f, -0.05f, 0.0f), { 0.5f, 0.1f, 0.5f }, metal);
        AddBox(ceilingPos + glm::vec3(0.0f, -0.60f, 0.0f), { 0.08f, 1.2f, 0.08f }, metal);

        AddBox(ceilingPos + glm::vec3(0.0f, -1.15f, 0.0f), { 1.6f, 0.08f, 0.08f }, metal);
        AddBox(ceilingPos + glm::vec3(0.0f, -1.15f, 0.0f), { 0.08f, 0.08f, 1.6f }, metal);

        AddBox(ceilingPos + glm::vec3(0.75f, -0.98f, 0.0f), { 0.22f, 0.28f, 0.22f }, bulb);
        AddBox(ceilingPos + glm::vec3(-0.75f, -0.98f, 0.0f), { 0.22f, 0.28f, 0.22f }, bulb);
        AddBox(ceilingPos + glm::vec3(0.0f, -0.98f, 0.75f), { 0.22f, 0.28f, 0.22f }, bulb);
        AddBox(ceilingPos + glm::vec3(0.0f, -0.98f, -0.75f), { 0.22f, 0.28f, 0.22f }, bulb);
    }

    void AddPlant(glm::vec3 base)
    {
        glm::vec3 stem = { 0.25f, 0.35f, 0.15f };
        glm::vec3 rimTint = { 0.88f, 0.88f, 0.88f };

        AddBox(base + glm::vec3(0.0f, 0.30f, 0.0f), { 0.55f, 0.60f, 0.55f }, white, { 0.0f, 0.0f, 0.0f }, &texPot, { 1.5f, 1.0f });
        AddBox(base + glm::vec3(0.0f, 0.61f, 0.0f), { 0.48f, 0.04f, 0.48f }, white, { 0.0f, 0.0f, 0.0f }, &texSoil, { 1.0f, 1.0f });

        AddBox(base + glm::vec3(0.0f, 0.95f, 0.0f), { 0.08f, 0.70f, 0.08f }, stem);
        AddBox(base + glm::vec3(0.0f, 1.30f, 0.0f), { 0.70f, 0.45f, 0.70f }, white, { 0.0f, 0.0f, 0.0f }, &texPlant, { 1.0f, 1.0f });
        AddBox(base + glm::vec3(0.0f, 1.65f, 0.0f), { 0.50f, 0.40f, 0.50f }, white, { 0.0f, 0.0f, 0.0f }, &texPlant, { 1.0f, 1.0f });
        AddBox(base + glm::vec3(0.0f, 1.95f, 0.0f), { 0.28f, 0.30f, 0.28f }, white, { 0.0f, 0.0f, 0.0f }, &texPlant, { 1.0f, 1.0f });
    }

    void AddStandingLamp(glm::vec3 base)
    {
        glm::vec3 metal = { 0.20f, 0.20f, 0.22f };
        glm::vec3 shade = { 0.95f, 0.90f, 0.72f };

        AddBox(base + glm::vec3(0.0f, 0.05f, 0.0f), { 0.50f, 0.10f, 0.50f }, metal);
        AddBox(base + glm::vec3(0.0f, 1.15f, 0.0f), { 0.07f, 2.20f, 0.07f }, metal);
        AddBox(base + glm::vec3(0.0f, 2.35f, 0.0f), { 0.55f, 0.50f, 0.55f }, shade);
    }

    void AddCatTree(glm::vec3 base)
    {
        glm::vec3 trimTint = { 0.88f, 0.88f, 0.88f }; // delikatny cień dla krawędzi i ścianek

        // Podstawa drapaka
        AddBox(base + glm::vec3(0.0f, 0.10f, 0.0f), { 3.4f, 0.20f, 3.4f }, trimTint, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 2.0f, 2.0f });

        // 4 nogi
        AddBox(base + glm::vec3(-1.2f, 1.50f, 1.2f), { 0.28f, 2.60f, 0.28f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTowerLegs, { 1.0f, 4.0f });
        AddBox(base + glm::vec3(1.2f, 2.20f, 1.2f), { 0.28f, 4.00f, 0.28f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTowerLegs, { 1.0f, 6.0f });
        AddBox(base + glm::vec3(1.2f, 2.20f, -1.2f), { 0.28f, 4.00f, 0.28f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTowerLegs, { 1.0f, 6.0f });
        AddBox(base + glm::vec3(-1.2f, 2.80f, -1.2f), { 0.28f, 5.20f, 0.28f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTowerLegs, { 1.0f, 8.0f });

        // Budka
        AddBox(base + glm::vec3(0.75f, 1.45f, 0.0f), { 1.60f, 0.12f, 2.20f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.5f, 1.5f });
        AddBox(base + glm::vec3(0.75f, 2.75f, 0.0f), { 1.70f, 0.14f, 2.30f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.5f, 1.5f });
        AddBox(base + glm::vec3(0.02f, 2.10f, 0.0f), { 0.14f, 1.18f, 2.20f }, trimTint, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.5f, 1.0f });
        AddBox(base + glm::vec3(1.48f, 2.10f, 0.0f), { 0.14f, 1.18f, 2.20f }, trimTint, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.5f, 1.0f });

        // Środkowa platforma 
        AddBox(base + glm::vec3(-0.95f, 2.85f, 0.0f), { 1.30f, 0.15f, 2.80f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.0f, 2.0f });

        // Górne półki
        AddBox(base + glm::vec3(0.0f, 4.25f, -1.0f), { 3.00f, 0.15f, 1.10f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 2.0f, 1.0f });
        AddBox(base + glm::vec3(1.05f, 4.25f, 0.4f), { 1.10f, 0.15f, 1.80f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.0f, 1.5f });

        // Sznurek i wisząca zabawka
        AddBox(base + glm::vec3(-0.30f, 3.85f, -0.60f), { 0.04f, 0.65f, 0.04f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTowerLegs, { 1.0f, 2.0f });
        AddBox(base + glm::vec3(-0.30f, 3.45f, -0.60f), { 0.24f, 0.24f, 0.24f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.0f, 1.0f });

        // Najwyższe legowisko
        AddBox(base + glm::vec3(-1.0f, 5.45f, -1.0f), { 1.30f, 0.14f, 1.30f }, white, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.0f, 1.0f });
        AddBox(base + glm::vec3(-1.0f, 5.62f, -1.60f), { 1.30f, 0.20f, 0.10f }, trimTint, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.0f, 0.3f });
        AddBox(base + glm::vec3(-1.0f, 5.62f, -0.40f), { 1.30f, 0.20f, 0.10f }, trimTint, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.0f, 0.3f });
        AddBox(base + glm::vec3(-1.60f, 5.62f, -1.0f), { 0.10f, 0.20f, 1.10f }, trimTint, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.0f, 0.3f });
        AddBox(base + glm::vec3(-0.40f, 5.62f, -1.0f), { 0.10f, 0.20f, 1.10f }, trimTint, { 0.0f, 0.0f, 0.0f }, &texCatTower, { 1.0f, 0.3f });
    }

    void AddCeilingRings()
    {
        // Linia 4 kółek pod sufitem: każde kolejne przesunięte w prawo (+X) i o 0.6 wyżej (+Y)
        // Kąt yaw = 90.0f ustawia otwór obręczy wzdłuż linii lotu (osi X)
        AddHangingRing(glm::vec3(-2.5f, 3.8f, -2.2f), 0.85f, 90.0f);
        AddHangingRing(glm::vec3(0.0f, 4.4f, -2.2f), 0.85f, 90.0f);
        AddHangingRing(glm::vec3(2.5f, 5.0f, -2.2f), 0.85f, 90.0f);
        AddHangingRing(glm::vec3(5.0f, 5.6f, -2.2f), 0.85f, 90.0f);
    }

    void AddHangingRing(glm::vec3 center, float radius, float yawDeg)
    {
        glm::vec3 ringColor = { 0.95f, 0.72f, 0.15f };
        glm::vec3 ropeColor = { 0.22f, 0.22f, 0.25f };

        const int segments = 20;
        const float thickness = 0.12f;
        const float segLength = 2.0f * radius * std::tan(glm::radians(180.0f / segments)) + 0.02f;

        float yawRad = glm::radians(yawDeg);
        float cosYaw = std::cos(yawRad);
        float sinYaw = std::sin(yawRad);

        for (int i = 0; i < segments; ++i)
        {
            float angleDeg = (360.0f / segments) * i;
            float angleRad = glm::radians(angleDeg);

            float localX = radius * std::cos(angleRad);
            float localY = radius * std::sin(angleRad);

            glm::vec3 worldOffset(
                localX * cosYaw,
                localY,
                -localX * sinYaw
            );

            AddBox(
                center + worldOffset,
                { segLength, thickness, thickness },
                ringColor,
                { 0.0f, yawDeg, angleDeg + 90.0f }
            );
        }

        float ceilingY = 7.0f;
        float ringTopY = center.y + radius;
        float ropeLength = ceilingY - ringTopY;

        if (ropeLength > 0.0f)
        {
            AddBox(
                { center.x, ringTopY + ropeLength * 0.5f, center.z },
                { 0.035f, ropeLength, 0.035f },
                ropeColor
            );
            AddBox(
                { center.x, ceilingY - 0.03f, center.z },
                { 0.18f, 0.06f, 0.18f },
                ropeColor
            );
        }
    }

    static std::unique_ptr<Mesh> CreateUnitCube()
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        glm::vec3 white(1.0f);
        float s = 0.5f;

        auto addFace = [&](glm::vec3 n, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d)
            {
                unsigned int start = static_cast<unsigned int>(vertices.size());
                vertices.push_back({ a, n, white, { 0.0f, 0.0f } });
                vertices.push_back({ b, n, white,{ 1.0f, 0.0f } });
                vertices.push_back({ c, n, white,{ 1.0f, 1.0f } });
                vertices.push_back({ d, n, white, { 0.0f, 1.0f } });
                indices.insert(indices.end(), { start, start + 1, start + 2, start, start + 2, start + 3 });
            };

        addFace({ 0,  0,  1 }, { -s,-s, s }, { s,-s, s }, { s, s, s }, { -s, s, s }); // front
        addFace({ 0,  0, -1 }, { -s,-s,-s }, { -s, s,-s }, { s, s,-s }, { s,-s,-s }); // back
        addFace({ 1,  0,  0 }, { s,-s,-s }, { s, s,-s }, { s, s, s }, { s,-s, s }); // right
        addFace({ -1,  0,  0 }, { -s,-s,-s }, { -s,-s, s }, { -s, s, s }, { -s, s,-s }); // left
        addFace({ 0,  1,  0 }, { -s, s,-s }, { -s, s, s }, { s, s, s }, { s, s,-s }); // up
        addFace({ 0, -1,  0 }, { -s,-s,-s }, { s,-s,-s }, { s,-s, s }, { -s,-s, s }); // down

        return std::make_unique<Mesh>(vertices, indices);
    }
};