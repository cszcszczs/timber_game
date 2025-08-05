// Include important C++ libraries here
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/WindowStyle.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>
#include <sstream>

using namespace sf;

// function declaration
void updateBranches(int seed);
const int NUMB_BRANCHES = 6;
Sprite branches[NUMB_BRANCHES];

// where is the player/branch?
// left or right
enum class side {LEFT, RIGHT, NONE};
side branchPositions[NUMB_BRANCHES];

int main()
{
    // create a video mode object
    VideoMode vm(1920, 1080);

    // create and open a window for the game
    RenderWindow window(vm, "Timber!!!", sf::Style::Fullscreen);

    // create a texture to hold a graphic on the screen
    Texture textureBackground;

    // load a graphic into the texture
    textureBackground.loadFromFile("../graphics/background.png");

    // create a sprite
    Sprite spriteBackground;

    // Attach the texture to the sprite
    spriteBackground.setTexture(textureBackground);

    // set the spirteBackground to cover the screen
    spriteBackground.setPosition(0, 0);

    // make a tree sprite
    Texture textureTree;
    textureTree.loadFromFile("../graphics/tree.png");
    Sprite spriteTree;
    spriteTree.setTexture(textureTree);
    spriteTree.setPosition(819, 0);

    // enhanced verion
    Texture textureTree2;
    textureTree2.loadFromFile("../graphics/tree2.png");
    Sprite spriteTree2;
    spriteTree2.setTexture(textureTree2);
    Sprite spriteTree3;
    spriteTree3.setTexture(textureTree2);
    Sprite spriteTree4;
    spriteTree4.setTexture(textureTree2);
    Sprite spriteTree5;
    spriteTree5.setTexture(textureTree2);

    spriteTree2.setPosition(20, 0);
    spriteTree3.setPosition(430, -200);
    spriteTree4.setPosition(1200, -200);
    spriteTree5.setPosition(1600, 0);

    // prepare the bee
    Texture textureBee;
    textureBee.loadFromFile("../graphics/bee.png");
    Sprite spriteBee;
    spriteBee.setTexture(textureBee);
    spriteBee.setPosition(0, 800);

    // is the bee currently moving?
    bool beeActive = false;

    // how fast can the bee fly
    float beeSpeed = 0.0f;

    // make 3 cloud sprites from 1 texture
    Texture textureCloud;

    // load 1 new texture
    textureCloud.loadFromFile("../graphics/cloud.png");

    // make the clouds with arrays
    const int NUM_CLOUDS = 6;
    Sprite clouds[NUM_CLOUDS];
    int cloudsSpeeds[NUM_CLOUDS];
    bool cloudsActive[NUM_CLOUDS];

    for(int i = 0; i < NUM_CLOUDS; i++)
    {
        clouds[i].setTexture(textureCloud);
        clouds[i].setPosition(-300, i * 150);
        cloudsActive[i] = false;
        cloudsSpeeds[i] = 0;
    }

    // variable to control time itself
    Clock clock;

    // time bar
    RectangleShape timeBar;
    float timeBarStartWidth = 400;
    float timeBarHeight = 80;
    timeBar.setSize(Vector2f(timeBarStartWidth, timeBarHeight));
    timeBar.setFillColor(Color::Red);
    timeBar.setPosition((1920 / 2) - timeBarStartWidth / 2, 980);

    Time gameTimeTotal;
    float timeRemaining = 6.0f;
    float timeBardWidthPerSecond = timeBarStartWidth / timeRemaining;

    // track whether the game is running
    bool paused = true;

    // draw some text
    int score = 0;
    Text messageText;
    Text scoreText;
    Text fpsText;

    // we need to choose a font
    Font font;
    font.loadFromFile("../fonts/KOMIKAP_.ttf");

    // set the font to our message
    messageText.setFont(font);
    scoreText.setFont(font);
    fpsText.setFont(font);

    // set up the fps text
    fpsText.setFillColor(Color::White);
    fpsText.setCharacterSize(100);
    fpsText.setPosition(1200, 20);

    // assign the actual message
    messageText.setString("Press Enter to start!");
    scoreText.setString("Score = 0");

    // make it really big
    messageText.setCharacterSize(75);
    scoreText.setCharacterSize(100);

    // choose a color
    messageText.setFillColor(Color::White);
    scoreText.setFillColor(Color::White);

    // position a text
    FloatRect textRect = messageText.getLocalBounds();
    messageText.setOrigin(textRect.left +
        textRect.width / 2.0f,
        textRect.top + textRect.height / 2.0f
    );
    messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);
    scoreText.setPosition(20, 20);

    // backgrounds for the text
    RectangleShape rect1;
    rect1.setFillColor(sf::Color(0, 0, 0, 150));
    rect1.setSize(Vector2f(600, 105));
    rect1.setPosition(0, 30);

    RectangleShape rect2;
    rect2.setFillColor(sf::Color(0, 0, 0, 150));
    rect2.setSize(Vector2f(1000, 105));
    rect2.setPosition(1150, 30);

    // prepare 6 branches
    Texture textureBranch;
    textureBranch.loadFromFile("../graphics/branch.png");

    // set the texture for each branch sprite
    for (int i = 0; i < NUMB_BRANCHES; i++)
    {
        branches[i].setTexture(textureBranch);
        branches[i].setPosition(-2000, -2000);
        // set the sprite's origin to dead centre
        // we can then spin it round without changin its position
        branches[i].setOrigin(220, 20);
    }

    // prepare the player
    Texture texturePlayer;
    texturePlayer.loadFromFile("../graphics/player.png");
    Sprite spritePlayer;
    spritePlayer.setTexture(texturePlayer);
    spritePlayer.setPosition(580, 720);

    // the player start on the left
    side playerSide = side::LEFT;

    // prepare the gravestone
    Texture textureRIP;
    textureRIP.loadFromFile("../graphics/rip.png");
    Sprite spriteRIP;
    spriteRIP.setTexture(textureRIP);
    spriteRIP.setPosition(600, 860);

    // prepare the axe
    Texture textureAxe;
    textureAxe.loadFromFile("../graphics/axe.png");
    Sprite spriteAxe;
    spriteAxe.setTexture(textureAxe);
    spriteAxe.setPosition(700, 830);

    // line the axe up with the tree
    const float AXE_POSITION_LEFT = 700;
    const float AXE_POSITION_RIGHT = 1075;

    // prepare the flying log
    Texture textureLog;
    textureLog.loadFromFile("../graphics/log.png");
    Sprite spriteLog;
    spriteLog.setTexture(textureLog);
    spriteLog.setPosition(810, 720);

    // some other useful log related variables
    bool logActive = false;
    float logSpeedX = 1000;
    float logSpeedY = -1500;

    // control the player input
    bool acceptInput = false;

    // prepare the sounds
    // the player chopping sound
    SoundBuffer chopBuffer;
    chopBuffer.loadFromFile("../sound/chop.wav");
    Sound chop;
    chop.setBuffer(chopBuffer);

    // the player has met his end under a branch
    SoundBuffer deathBuffer;
    deathBuffer.loadFromFile("../sound/death.wav");
    Sound death;
    death.setBuffer(deathBuffer);

    // out of time
    SoundBuffer ootBuffer;
    ootBuffer.loadFromFile("../sound/out_of_time.wav");
    Sound outOfTime;
    outOfTime.setBuffer(ootBuffer);

    // control the drawing of the score
    int lasDrawn = 0;

    // main game loop
    while (window.isOpen())
    {
        Event event;
        while(window.pollEvent(event))
        {
            if (event.type == Event::KeyReleased && !paused)
            {
                // listen for key presses again
                acceptInput = true;

                // hide the axe
                spriteAxe.setPosition(2000, spriteAxe.getPosition().y);
            }
        }

        /*
        ****************************************
        Handle the players input
        ****************************************
        */

        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        // start the game
        if (Keyboard::isKeyPressed(Keyboard::Return))
        {
            paused = false;

            // reset the time and the score
            score = 0;
            timeRemaining = 6;

            // make all the branchges disappear - starting in the second position
            for(int i = 0; i < NUMB_BRANCHES; i++)
            {
                branchPositions[i] = side::NONE;
            }

            // make sure the gravestone is hidden
            spriteRIP.setPosition(675, 2000);

            // move the player into position
            spritePlayer.setPosition(580, 720);

            acceptInput = true;
        }

        // wrap the player controls to make sure we are accepting input
        if (acceptInput)
        {
            // more code here
            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                // make sure the playeris on the right
                playerSide = side::RIGHT;
                score++;

                // add to the amount of time remaining, game dificult
                timeRemaining += (2 / score) + .15;

                spriteAxe.setPosition(AXE_POSITION_RIGHT, spriteAxe.getPosition().y);
                spritePlayer.setPosition(1200, 720);

                // update the branches
                updateBranches(score);

                // set the log plying to the left
                spriteLog.setPosition(810, 720);
                logSpeedX = -5000;
                logActive = true;

                acceptInput = false;

                // play a chop sound
                chop.play();
            }

            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                // make sure the player is on the left
                playerSide = side::LEFT;
                score++;

                // add to the amount of time remaining
                timeRemaining += (2 / score) + .15;

                spriteAxe.setPosition(AXE_POSITION_LEFT, spriteAxe.getPosition().y);
                spritePlayer.setPosition(580, 720);

                // update the branches
                updateBranches(score);

                // set the log flying
                spriteLog.setPosition(810, 720);
                logSpeedX = 5000;
                logActive = true;

                acceptInput = false;

                // play a chop sound
                chop.play();
            }
        }

        /****************************************
        Update the scene
        ****************************************
        */

        if (!paused)
        {
            // measure time
            Time dt = clock.restart();

            // substract from the amount of time remaining
            timeRemaining -= dt.asSeconds();
            // size up the time bar
            timeBar.setSize(Vector2f(timeBardWidthPerSecond * timeRemaining, timeBarHeight));

            if (timeRemaining <= 0.0f)
            {
                // pause the game
                paused = true;

                // change the message shown to the player
                messageText.setString("Out of time!!");

                // reposition the text based on its new size
                FloatRect textRect = messageText.getLocalBounds();
                messageText.setOrigin(textRect.left +
                    textRect.width / 2.0f,
                    textRect.top +
                    textRect.height / 2.0f
                );
                messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);

                // play the out of time sound
                outOfTime.play();
            }

            // setup the bee
            if (!beeActive)
            {
                // How fast is the bee
                srand((int)time(0));
                beeSpeed = (rand() % 200) + 200;

                // how high is the bee
                srand((int)time(0) * 10);
                float height = (rand() % 500) + 500;
                spriteBee.setPosition(2000, height);
                beeActive = true;
            }
            else
            { // move the bee
                spriteBee.setPosition(
                    spriteBee.getPosition().x -
                        (beeSpeed * dt.asSeconds()),
                    spriteBee.getPosition().y);

                // has the bee reached the left-hand edge of the screen?
                if (spriteBee.getPosition().x < -100)
                {
                    // set it up ready to be a whole new bee next frame
                    beeActive = false;
                }
            }

            // manage the clouds
            for (int i = 0; i < NUM_CLOUDS; i++)
            {
                if(!cloudsActive[i])
                {
                    // how fast is the cloud
                    srand((int)time(0) * i);
                    cloudsSpeeds[i] = (rand() % 200);

                    // how high is the cloud
                    srand((int)time(0) * i);
                    float height = (rand() % 150);
                    clouds[i].setPosition(-200, height);
                    cloudsActive[i] = true;
                }
                else
                {
                    // set the new position
                    clouds[i].setPosition(
                        clouds[i].getPosition().x +
                        (cloudsSpeeds[i] * dt.asSeconds()),
                        clouds[i].getPosition().y
                    );

                    // has the cloud rached the right hand edge of the screen?
                    if (clouds[i].getPosition().x > 1920)
                    {
                        // set it up ready to be a whole new cloud next frame
                        cloudsActive[i] = false;
                    }
                }
            }

            // draw the score and the frame rate once every 100 frames
            lasDrawn++;
            if (lasDrawn == 100)
            {
                // update the score text
                std::stringstream ss;
                ss << "Score = " << score;
                scoreText.setString(ss.str());

                // draw the fps
                std::stringstream ss2;
                ss2 << "FPS = " << 1 / dt.asSeconds();
                fpsText.setString(ss2.str());
                lasDrawn = 0;
            }

            // update the branch sprites
            for(int i = 0; i < NUMB_BRANCHES; i++)
            {
                float height = i * 150;
                if (branchPositions[i] == side::LEFT)
                {
                    // move the sprite to the left side
                    branches[i].setPosition(610, height);
                    // flip the sprite round the other way
                    branches[i].setOrigin(220, 40);
                    branches[i].setRotation(180);
                } else if (branchPositions[i] == side::RIGHT)
                {
                    // move the sprite to the right side
                    branches[i].setPosition(1330, height);
                    // set the sprite rotation to normal
                    branches[i].setOrigin(220, 40);
                    branches[i].setRotation(0);
                } else
                {
                    // hide the branch
                    branches[i].setPosition(3000, height);
                }
            }

            // handle a flying log
            if (logActive)
            {
                spriteLog.setPosition(
                    spriteLog.getPosition().x + (logSpeedX * dt.asSeconds()),
                    spriteLog.getPosition().y + (logSpeedY * dt.asSeconds())
                );

                // has the log reached the right hand edge?
                if (spriteLog.getPosition().x < -100 || spriteLog.getPosition().x > 2000)
                {
                    // set it up ready to be awhole new log next frame
                    logActive = false;
                    spriteLog.setPosition(810, 720);
                }
            }

            // has the player been squished by a branch?
            if (branchPositions[5] == playerSide)
            {
                // death
                paused = true;
                acceptInput = false;

                // draw the gravestone
                spriteRIP.setPosition(525, 760);

                // hide the player
                spritePlayer.setPosition(2000, 660);

                // change the text of the message
                messageText.setString("SQUISHED!!");

                // center it on the screen
                FloatRect textRect = messageText.getLocalBounds();
                messageText.setOrigin(
                    textRect.left + textRect.width / 2.0f,
                    textRect.top + textRect.height / 2.0f
                );
                messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);

                // play the death sound
                death.play();
            }
        } // end if(!paused)

        /*
        ****************************************
        Draw the scene
        ****************************************
        */

        // clear everything from the las frame
        window.clear();

        // draw our game scene here
        window.draw(spriteBackground);

        // draw the clouds
        for(int i = 0; i < NUM_CLOUDS; i++)
        {
            window.draw(clouds[i]);
        }

        // enhanced version
        window.draw(spriteTree2);
        window.draw(spriteTree3);
        window.draw(spriteTree4);
        window.draw(spriteTree5);

        // draw the branches
        for (int i = 0; i < NUMB_BRANCHES; i++)
        {
            window.draw(branches[i]);
        }

        // draw the tree
        window.draw(spriteTree);

        // draw the player
        window.draw(spritePlayer);

        // draw the axw
        window.draw(spriteAxe);

        // draw the flying log
        window.draw(spriteLog);

        // draw the gravestone
        window.draw(spriteRIP);

        // draw backgrounds for the text
        window.draw(rect1);
        window.draw(rect2);

        // draw the insect
        window.draw(spriteBee);

        // draw the score
        window.draw(scoreText);

        // draw the fps
        window.draw(fpsText);

        // draw the timebar
        window.draw(timeBar);

        if (paused)
        {
            // draw our message
            window.draw(messageText);
        }

        // show everything we just drew
        window.display();
    }
    return 0;
}

// function definition
void updateBranches(int seed)
{
   // move all the branches down one place
   for (int j = NUMB_BRANCHES - 1; j > 0; j--)
   {
       branchPositions[j] = branchPositions[j - 1];
   }
   // spawn a new branch at position 0
   // LEFT, RIGHT or NONE
   srand((int) time(0) + seed);
   int r = (rand() % 5);
   switch (r) {
        case 0:
            branchPositions[0] = side::LEFT;
            break;
        case 1:
            branchPositions[0]  = side::RIGHT;
            break;
        default:
            branchPositions[0] = side::NONE;
            break;
   }
}
