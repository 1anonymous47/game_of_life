#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <time.h>
using namespace std;


const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 800;

const uint64_t gridsizex = 500;
const uint64_t gridsizey = 500;
int grid[gridsizex][gridsizey];
int newgrid[gridsizex][gridsizey];

void gridchecker(int x, int y, int* lives, int* deads) {
    if(x>=gridsizex)
    {
        *deads=*deads+1;
    }
    else if (y>=gridsizey)
    {
        *deads=*deads+1;
    }
    else if (y<=0)
    {
        *deads=*deads+1;
    }
    else if (y<=0)
    {
        *deads=*deads+1;
    }
    
    else if (grid[x][y] == 1) {
        *lives = *lives + 1;
    } 
    else 
    {
        *deads = *deads + 1;
    }
}

int mod(int a, int m) {
    return ((a % m) + m) % m;
}


int main()
{
    srand(time(NULL));

    int pause = 1;
    cout<<gridsizex<<" "<<gridsizey<<endl;
   
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH,WINDOW_HEIGHT}), "SFML window");
    window.setFramerateLimit(144);
    sf::View view;
    view.setCenter({10,10});
    view.setSize({1000,1000});
    
    sf::RectangleShape gridrect;
    gridrect.setSize({4.0f,4.0f});

    sf::Image Image({gridsizex*4,gridsizey*4},sf::Color::Black);

    for(int i=0;i<gridsizex;i++)
    {
        for(int j=0;j<gridsizey;j++)
        {
            //grid[i][j]=rand()%2;
            //int s = rand()%2;
            grid[i][j]=0;
            
        }
    }
    grid[10][26] = 1;

    grid[11][24] = 1;
    grid[11][26] = 1;

    grid[12][14] = 1;
    grid[12][15] = 1;
    grid[12][22] = 1;
    grid[12][23] = 1;
    grid[12][36] = 1;
    grid[12][37] = 1;

    grid[13][13] = 1;
    grid[13][17] = 1;
    grid[13][22] = 1;
    grid[13][23] = 1;
    grid[13][36] = 1;
    grid[13][37] = 1;

    grid[14][2] = 1;
    grid[14][3] = 1;
    grid[14][12] = 1;
    grid[14][18] = 1;
    grid[14][22] = 1;
    grid[14][23] = 1;

    grid[15][2] = 1;
    grid[15][3] = 1;
    grid[15][12] = 1;
    grid[15][16] = 1;
    grid[15][18] = 1;
    grid[15][19] = 1;
    grid[15][24] = 1;
    grid[15][26] = 1;

    grid[16][12] = 1;
    grid[16][18] = 1;
    grid[16][26] = 1;

    grid[17][13] = 1;
    grid[17][17] = 1;

    grid[18][14] = 1;
    grid[18][15] = 1;

    sf::Texture text;
    text.loadFromImage(Image);

    sf::Sprite sprite(text);
    
    



    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
                
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P))
            {
                pause = 0;
            }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::O))
            {
                pause = 1;
            }


            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            {
                cout<<view.getViewport().position.x<<endl;
            }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            {
                pause = 1;
            }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
            {
                pause = 0;
            }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
            {
                pause = 1;
            }


            if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
            {
                sf::Vector2i mousepos = {sf::Mouse::getPosition(window).x,sf::Mouse::getPosition(window).y};
                newgrid[(mousepos.x)/4][(mousepos.y)/4]=1;
                pause = 0;
            }

        }

        window.clear(sf::Color::Black);


        for(int i=0;i<gridsizex;i++)
        {
            for(int j=0;j<gridsizey;j++)
            {
                if(pause==1)
                {
                    int lives = 0;
                    int deads = 0;

                    // gridchecker(mod(i - 1, gridsizex), mod(j - 1, gridsizey), &lives, &deads);
                    // gridchecker(mod(i - 1, gridsizex), mod(j, gridsizey), &lives, &deads);
                    // gridchecker(mod(i - 1, gridsizex), mod(j + 1, gridsizey), &lives, &deads);
                    // gridchecker(mod(i, gridsizex), mod(j - 1, gridsizey), &lives, &deads);
                    // gridchecker(mod(i, gridsizex), mod(j + 1, gridsizey), &lives, &deads);
                    // gridchecker(mod(i + 1, gridsizex), mod(j - 1, gridsizey), &lives, &deads);
                    // gridchecker(mod(i + 1, gridsizex), mod(j, gridsizey), &lives, &deads);
                    // gridchecker(mod(i + 1, gridsizex), mod(j + 1, gridsizey), &lives, &deads);

                    gridchecker((i - 1),(j - 1), &lives, &deads);
                    gridchecker((i - 1),(j), &lives, &deads);
                    gridchecker((i - 1),(j + 1), &lives, &deads);
                    gridchecker((i),(j - 1), &lives, &deads);
                    gridchecker((i), (j + 1), &lives, &deads);
                    gridchecker((i + 1),(j - 1), &lives, &deads);
                    gridchecker((i + 1),(j), &lives, &deads);
                    gridchecker((i + 1),(j + 1), &lives, &deads);

                    if (grid[i][j] == 1) {
                        if (lives < 2 || lives > 3)
                            newgrid[i][j] = 0;
                        else
                            newgrid[i][j] = 1;
                    } else {
                        if (lives == 3)
                            newgrid[i][j] = 1;
                        else
                            newgrid[i][j] = 0;
                    }
                }
                if(grid[i][j]==1)
                {
                    gridrect.setFillColor(sf::Color::White);
                    gridrect.setPosition(sf::Vector2f{(i*4),(j*4)});
                    window.draw(gridrect);
                    // Image.setPixel({(i),(j)},sf::Color::White);
                    // Image.setPixel({(i),(j)+1},sf::Color::White);
                    // Image.setPixel({(i)+1,(j)},sf::Color::White);
                    // Image.setPixel({(i)+1,(j)+1},sf::Color::White);
                }
                else
                {
                    // Image.setPixel({(i),(j)},sf::Color::Black);
                    // Image.setPixel({(i),(j)+1},sf::Color::Black);
                    // Image.setPixel({(i)+1,(j)},sf::Color::Black);
                    // Image.setPixel({(i)+1,(j)+1},sf::Color::Black);
                }
            }
        }
        // text.update(Image);
        // window.draw(sprite);

        for(int i=0;i<gridsizex;i++)
        {
            for(int j=0;j<gridsizey;j++)
            {
                grid[i][j]=newgrid[i][j];
            }
        }
        
        window.display();
    }
}