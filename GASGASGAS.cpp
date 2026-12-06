#include "Engine.h"

#define PI 3.14159265358979323846
#define WIDTH 640
#define HEIGHT 480
constexpr float HORIZON = HEIGHT / 2.0f;
/*
    Primero de todo, perdon por el espaguetti aqui presenciado.
    Segundo, Esto ha sido hecho gracias a la guia de code it yourself, aunque he freestyleado un poco
    Tercero, no sé como funcionan las CMakeLists, ayuda.
*/
class Car
{
    public:
        Rectangle carrect;
        int nposition = WIDTH/2;
        float fposition = 0.0f;
        float Distance = 0.0f;
        float accel = 2.0f;
        float speed = 0.0f;
        float Offset = 0.0f;
        int TrackSection = 0;
        float TargetCurvature = 0.0f;
        float Curvature = 0.0f;
        float deltaCurvature = 0.0f;
        float TrackDistance = 1310.0f;
        float playercurvature = 0.0f;

        int Laps = 0;
        Car(SDL_Renderer* renderer): carrect(renderer, SDL_Color{255,132,0,255}, Vector2(320-20, HEIGHT-100), Vector2(40,70))
        {
            carrect.SetFilled(true);
        }

        void UpdateCar()
        {
            fposition = playercurvature - Curvature;
            nposition = WIDTH/2 + ((WIDTH*fposition)/2) -7;
            carrect.SetPosition(Vector2(nposition, HEIGHT-100));
            //si, el coche es un cuadrado, me da pereza meter una imagen de coche, hay que ecghar imaginaciona la vida
            carrect.Draw();
        }
        void Updatedistance(Input& input, float dt, std::vector<Vector2> Track)
        {
            if(input.IsDown(SDL_SCANCODE_A))
            {
                playercurvature -= 0.7f*dt;
            }
            if(input.IsDown(SDL_SCANCODE_D))
            {
                playercurvature += 0.7f*dt;
            }

            if(abs(playercurvature-Curvature) >= 0.8f)
            {
                speed -= 5.0f*dt;
            }
            if(input.IsDown(SDL_SCANCODE_W))
            {
                speed += accel*dt;
            }
            else
            {
                speed -= dt;
            }
            if(speed < 0.0f) speed = 0.0f;
            if(speed > 1.0f) speed = 1.0f;
            Distance += (speed*50)*dt;

            if(Distance >= TrackDistance)
            {
                Distance -= TrackDistance;
                Offset = 0;
                TrackSection = 0;
                Laps += 1;
            }
            while(TrackSection < Track.size() && Offset <= Distance)
            {
                Offset += Track[TrackSection].y;
                TrackSection++;
            }

            TargetCurvature = Track[TrackSection-1].x;
            deltaCurvature = (TargetCurvature - Curvature)*dt*speed;
            Curvature += deltaCurvature;
        }
};

class Road
{
    public:
        std::vector<Vector2> vecTrack;

    Road()
    {
        vecTrack.push_back(Vector2(0.0f, 10.0f));
        vecTrack.push_back(Vector2(0.0f, 200.0f));
        vecTrack.push_back(Vector2(1.0f, 200.0f));
        vecTrack.push_back(Vector2(0.0f, 400.0f));
        vecTrack.push_back(Vector2(-1.0f, 100.0f));
        vecTrack.push_back(Vector2(0.0f, 200.0f));
        vecTrack.push_back(Vector2(1.0f, 200.0f));
    }
    void Update(SDL_Renderer* renderer,Car& car)
    {
        for(int y = 0; y < HEIGHT/2; y++)
        {
            for(int x = 0; x < WIDTH; x++)
            {
                float Perspective = float(y)/(HEIGHT/2);

                float Middle = 0.5f + car.Curvature * pow(1.0f-Perspective, 3);
                float Roadwidth = 0.1f + Perspective*0.8f;
                float clipWidth = Roadwidth * 0.15f;

                Roadwidth *= 0.5f;

                int LGrass = (Middle-Roadwidth - clipWidth) * WIDTH;
                int LClip = (Middle-Roadwidth) * WIDTH;
                int RGrass = (Middle+Roadwidth + clipWidth) * WIDTH;
                int RClip = (Middle+Roadwidth) * WIDTH;

                SDL_Color Grasscolor = sin(20.0f*pow(1.0f - Perspective, 3) + car.Distance * 0.1f) > 0.0f ? SDL_Color{0,255,0,255}:SDL_Color{0,150,0,255};
                SDL_Color ClipColor = sin(20.0f*pow(1.0f - Perspective, 2) + car.Distance) > 0.0f ? SDL_Color{255,0,0,255}:SDL_Color{255,255, 255 ,255};
                SDL_Color RoadColor = (car.TrackSection-1) == 0? SDL_Color{255,255,255,255} : SDL_Color{100,100,100,255};
                int row = HEIGHT / 2 + y;
                if(x >= 0 && x<LGrass)
                {
                    Rectangle rect = Rectangle(renderer, Grasscolor, Vector2(x, row), Vector2(1,1));
                    rect.Draw();
                }
                if(x >= LGrass && x<LClip)
                {
                    Rectangle rect = Rectangle(renderer, ClipColor, Vector2(x, row), Vector2(1,1));
                    rect.Draw();
                }
                if(x >= LClip && x<RClip)
                {
                    Rectangle rect = Rectangle(renderer, RoadColor, Vector2(x, row), Vector2(1,1));
                    rect.Draw();
                }
                if(x >= RClip && x<RGrass)
                {
                    Rectangle rect = Rectangle(renderer, ClipColor, Vector2(x, row), Vector2(1,1));
                    rect.Draw();
                }
                if(x >= RGrass && x<WIDTH)
                {
                    Rectangle rect = Rectangle(renderer, Grasscolor, Vector2(x, row), Vector2(1,1));
                    rect.Draw();
                }
            }
        }
    }

};

class Displayer
{
    public:
        
        
};


int main()
{
    Window window = Window("CAR", WIDTH, HEIGHT);
    if (!window.IsValid()) return 1;
    TTF_Font* font = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 24);
    if (!font)
    {
        SDL_Log("Fuente: %s", SDL_GetError());
        return 1;
    }
    Timer timer(60);
    Input input;
    Road road;
    Car car(window.GetRenderer());
    Label label = Label(window.GetRenderer(), font, SDL_Color{255,255,255,255}, Vector2(10, 10));
    while(true)
    {
        float dt = timer.Tick();
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                return 0;
            }
        }
        label.SetText("Laps: " + std::to_string(car.Laps) + "     " + "TrackDistance: " + std::to_string(int(car.Distance)));
        input.Update();
        car.Updatedistance(input, dt, road.vecTrack);
        window.Clear(SDL_Color{0, 0, 0, 255});
        road.Update(window.GetRenderer(), car);
        car.UpdateCar();
        label.Draw();
        window.Present();
        timer.Wait();
    }

    return 0;
}

