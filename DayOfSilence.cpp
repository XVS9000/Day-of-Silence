//nuget package inclusions!!!!
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
#include <vector>
#include <SFML/Audio.hpp>


//namespaces
using namespace std;
using namespace sf;
using namespace sfp;

const float PLAYER_SPEED = 0.2;


//texture loader. if texture does not exist, then throw an error
void loadTexture(Texture &tex, string filename) {
    if (!tex.loadFromFile(filename)) {
        cout << "Could not load " << filename << endl;
        exit(5);
    }
}

//Sound effect loader. If the sound effect being played doesn't exist, then the program is closed
//Otherwise, it converts the soundBuffer to a sound and plays it in the environemnt.
void loadSFX(string filename) {
    SoundBuffer sfx;
    if (!sfx.loadFromFile(filename)) {
        cout << "Could not load SFX " << filename << endl;
        exit(5);
    }
    Sound sound;
    sound.setBuffer(sfx);
    sound.play();
}

//Music loader; similar to the sound effect loader. If the sound effect being played doesn't exist, then the program is closed
//Otherwise, the music will play in the game.
void loadMusic(string filename) {
    Music music;
    //this loads the bg music
    if (!music.openFromFile(filename)) {
        cout << "Failed to load music track " << filename;
        exit(5);
    }
    music.play();
}

//text loader to load text
Vector2f GetTextSize(Text text) {
    FloatRect r = text.getGlobalBounds(); // find the full bounds of the text box and then render it based on width and height
    return Vector2f(r.width, r.height);
}

//Player movement. Can be moved up, left, down, and right with WASD controls. Player position is-
//updated based on current position, tick, and constant player speed.
void movePlayer(PhysicsSprite &player, int elapsedMS, string&playerfile, string&bulletfile) {
    //Player moves right
    if (Keyboard::isKeyPressed(Keyboard::D)) {
        Vector2f newPos(player.getCenter());
        newPos.x = newPos.x + (PLAYER_SPEED * elapsedMS);
        player.setCenter(newPos);
        playerfile = "survivor.png";
        bulletfile = "bullet.png";
    }
    //Player moves left
    if (Keyboard::isKeyPressed(Keyboard::A)) {
        Vector2f newPos(player.getCenter());
        newPos.x = newPos.x - (PLAYER_SPEED * elapsedMS);
        player.setCenter(newPos);
        playerfile = "survivorleft.png";
        bulletfile = "bulletleft.png";
    }
    //Player moves down
    if (Keyboard::isKeyPressed(Keyboard::S)) {
        Vector2f newPos(player.getCenter());
        newPos.y = newPos.y + (PLAYER_SPEED * elapsedMS);
        player.setCenter(newPos);
        playerfile = "survivordown.png";
        bulletfile = "bulletback.png";
        
    }
    //Player moves up
    if (Keyboard::isKeyPressed(Keyboard::W)) {
        Vector2f newPos(player.getCenter());
        newPos.y = newPos.y - (PLAYER_SPEED * elapsedMS);
        player.setCenter(newPos);
        playerfile = "survivorup.png";
        bulletfile = "bulletforward.png";
    }
}

//let us begin. main class!!!
bool playingGame;

Font fnt;
list<int> scoreboard();

int main()
{
    //window render
    RenderWindow window(VideoMode(800, 600), "Day of Silence");
    Music music;
    //this loads the bg music
    if (!music.openFromFile("resurrections.ogg")) {
        cout << "Failed to load music track";
        exit(5);
    }
    music.play();
    music.setLoop(true);

    bool gameRunning = true;
    while (gameRunning) {
        bool gunHoistered = true;
        bool mainMenu = true;
        bool prologue = true;
        bool lookingScoreBoard(false);
        bool viewingCredits(false);
        int score(0);
        string playerstatus("");
        string playerSpriteFile = "survivor.png";
        string bulletSpriteFile = "bullet.png";
        string barricadeSpriteFile = "barricadesfull.png";
        string backgroundImageFile = "zombietitle.png";
        Texture backgroundTexture;
        Sprite background;
        background.setPosition(0, 0);

        

        loadTexture(backgroundTexture, backgroundImageFile);
        Image backgroundImage = backgroundTexture.copyToImage();

        

        //bunch of sound stuff
        SoundBuffer gunshotBuffer;
        if (!gunshotBuffer.loadFromFile("gunshot.ogg")) {
            cout << "could not load gunshot.ogg" << endl;
            exit(5);
        }
        Sound gunshot;
        gunshot.setBuffer(gunshotBuffer);

        SoundBuffer hordeScreamBuffer;
        if (!hordeScreamBuffer.loadFromFile("hordeScream.ogg")) {
            cout << "could not load sound" << endl;
            exit(5);
        }
        Sound hordeScream;
        hordeScream.setBuffer(hordeScreamBuffer);

        SoundBuffer menuBuffer;
        if (!menuBuffer.loadFromFile("menu.ogg")) {
            cout << "could not load sound" << endl;
            exit(5);
        }
        Sound menuSound;
        menuSound.setBuffer(menuBuffer);

        SoundBuffer zombieDeathSoundBuffer;
        if (!zombieDeathSoundBuffer.loadFromFile("zombie death.ogg")) {
            cout << "could not load zombie death.ogg" << endl;
            exit(5);
        }
        Sound zombieDeathSound;
        zombieDeathSound.setBuffer(zombieDeathSoundBuffer);

        SoundBuffer zombieSpawnBuffer;
        if (!zombieSpawnBuffer.loadFromFile("zombiespawn.ogg")) {
            cout << "could not load zombiespawn.ogg" << endl;
            exit(5);
        }
        Sound zombieSpawn;
        zombieSpawn.setBuffer(zombieSpawnBuffer);

        

        //loading text and stuff on screen
        if (!fnt.loadFromFile("arial.ttf")) {
            cout << "Could not load font." << endl;
            exit(3);
        }

        while (mainMenu) {
            backgroundImageFile = "zombietitle.png";
            backgroundTexture.loadFromImage(backgroundImage);
            background.setTexture(backgroundTexture);
            window.draw(background);
            window.display();

            if (Keyboard::isKeyPressed(Keyboard::Num1)) {
                cout << "acknowledged";
                menuSound.play();
                playingGame = true;
                mainMenu = false;
                window.clear();
            }
            if (Keyboard::isKeyPressed(Keyboard::Num2)) {
                viewingCredits = true;
                menuSound.play();
                mainMenu = false;
            }
            if (Keyboard::isKeyPressed(Keyboard::Num0)) {
                return 0;
            }
            }

        while (viewingCredits) {
            window.clear();
            Text CreditsTitle;
            Text creditInfoMe;
            Text YN;
            Vector2f size;

            CreditsTitle.setString("Credits");
            CreditsTitle.setFillColor(Color(255, 255, 0));
            creditInfoMe.setString("Artwork - Me\nMusic Arrangement - Me\nSprite Work - Me\nProgramming - Me, GeeksForGeeks.com, StackOverflow\nLevel Design - Danielle Vargas\n\nSFMLPhysics library - Jeffery Kesselman\nSound Effects - freesfx.org");

            creditInfoMe.setFont(fnt);
            CreditsTitle.setFont(fnt);
            YN.setFont(fnt);

            YN.setString("\n(Press [Enter] to return to the main menu.)");
            size = GetTextSize(CreditsTitle);
            CreditsTitle.setPosition(400 - (size.x / 2), 50 - (size.y / 2));
            size = GetTextSize(creditInfoMe);
            creditInfoMe.setPosition(400 - (size.x / 2), 225 - (size.y / 2));
            size = GetTextSize(YN);
            YN.setPosition(400 - (size.x / 2), 400 - (size.y / 2));
            window.draw(CreditsTitle);
            window.draw(creditInfoMe);
            window.draw(YN);
            window.display();

            if (Keyboard::isKeyPressed(Keyboard::Enter)) {
                viewingCredits = false;
                mainMenu = true;
            }

        }
            //main game loop
        while (playingGame) {

            bool prologue(true);
            int Choice(0);
            int bullets(40);
            int zombieCount = 30;
            int barricadeDamage(3);

            while (prologue) {
                window.clear();
                Text prologueHead;
                Text prologueText;
                Text choices;

                Text YN;
                Vector2f size;

                if (Choice == 1) {
                    
                    prologueHead.setString("Choice 1: Scavenge");
                    prologueHead.setFillColor(Color(255, 255, 0));
                    prologueHead.setFont(fnt);

                    prologueText.setCharacterSize(20);
                    prologueText.setString("With the small amount of time you have, you decide to scavenge your \nlocal gunshop for supplies.\nYou manage to allocate a sufficeable amount of bullets. \nHopefully, they'll be enough.");
                    prologueText.setFont(fnt);

                    YN.setFont(fnt);
                    YN.setString("[ACQUIRED +20 BULLETS]");
                    YN.setFillColor(Color(255, 255, 0));

                    choices.setString("The sun is setting. You need to head back now\n\nFrom what you can tell, there are " + to_string(zombieCount) + " of them.\n                           Are you ready?\n\n                                 [Y]");
                    choices.setCharacterSize(25);
                    choices.setFont(fnt);
                }
                else if (Choice == 2) {
                    prologueHead.setString("Choice 2: Fortify");
                    prologueHead.setFillColor(Color(255, 255, 0));
                    prologueHead.setFont(fnt);

                    prologueText.setCharacterSize(20);
                    prologueText.setString("While there is still some sunlight left, you begin fortifying your barricades\nthe best that you think you can.\nYour handywork isn't perfect,\n but it'll probably help for the coming night.");
                    prologueText.setFont(fnt);

                    YN.setFont(fnt);
                    YN.setString("[BARRICADE HEALTH +1]");
                    YN.setFillColor(Color(255, 255, 0));

                    choices.setString("The sun is setting. You need to head back now\n\nFrom what you can tell, there are " + to_string(zombieCount) + " of them.\n                           Are you ready?\n\n                                 [Y]");
                    choices.setCharacterSize(25);
                    choices.setFont(fnt);
                }
                else if (Choice == 3) {
                    prologueHead.setString("Choice 3: Hunt");
                    prologueHead.setFillColor(Color(255, 255, 0));
                    prologueHead.setFont(fnt);

                    prologueText.setCharacterSize(20);
                    prologueText.setString("With time left to spare, you decide to let off some stress\n on a wandering herd of the perished. Picking them off gratifies you greatly,\n and you feel safer returning to your walls.");
                    prologueText.setFont(fnt);

                    YN.setFont(fnt);
                    YN.setString("[ZOMBIES RERDUCED BY 15]");
                    YN.setFillColor(Color(255, 255, 0));

                    choices.setString("The sun is setting. You need to head back now\n\nFrom what you can tell, there are " + to_string(zombieCount-15) + " of them.\n                           Are you ready?\n\n                                 [Y]");
                    choices.setCharacterSize(25);
                    choices.setFont(fnt);
                }
                else if (Choice == 4) {
                    prologueHead.setString("Choice 4: Do Nothing");
                    prologueHead.setFillColor(Color(255, 255, 0));
                    prologueHead.setFont(fnt);

                    prologueText.setCharacterSize(20);
                    prologueText.setString("Well, that was kind of dumb.");
                    prologueText.setFont(fnt);

                    YN.setFont(fnt);
                    YN.setString("");

                    choices.setString("The sun is setting. You need to head back now\n\nFrom what you can tell, there are " + to_string(zombieCount) + " of them.\n                           Are you ready?\n\n                              [Y]");
                    choices.setCharacterSize(25);
                    choices.setFont(fnt);
                
                }
                else if (Choice == 0){
                    prologueHead.setString("Prologue");
                    prologueHead.setFillColor(Color(255, 255, 0));
                    prologueHead.setFont(fnt);

                    prologueText.setCharacterSize(20);
                    prologueText.setString("You are a survivor. \nYou remember nothing about the life you lived before today, \nand cannot recall your own name.\nThe past doesn't matter so much when the present is a constant danger.\nTonight, a horde is coming to your barricades. \n\nYou have only so long to prepare.");
                    prologueText.setFont(fnt);

                    YN.setFont(fnt);
                    YN.setString("\nWhat will you do?");
                    YN.setFillColor(Color(255, 255, 0));

                    choices.setString("[W] - Scavenge for supplies\n[A] - Fortify Barricades\n[S] - Hunt\n[D] - Do Nothing");
                    choices.setFont(fnt);
                }
                

                


                size = GetTextSize(prologueHead);
                prologueHead.setPosition(400 - (size.x / 2), 50 - (size.y / 2));
                size = GetTextSize(prologueText);
                prologueText.setPosition(400 - (size.x / 2), 225 - (size.y / 2));
                size = GetTextSize(YN);
                YN.setPosition(400 - (size.x / 2), 325 - (size.y / 2));
                size = GetTextSize(choices);
                choices.setPosition(400 - (size.x / 2), 450 - (size.y / 2));
                
                window.draw(prologueHead);
                window.draw(prologueText);
                window.draw(choices);
                window.draw(YN);
                window.display();

                if (Keyboard::isKeyPressed(Keyboard::W)) {
                    menuSound.play();
                    Choice = 1;
                }
                if (Keyboard::isKeyPressed(Keyboard::A)) {
                    menuSound.play();
                    Choice = 2;

                }
                if (Keyboard::isKeyPressed(Keyboard::S)) {
                    menuSound.play();
                    Choice = 3;
                }
                if (Keyboard::isKeyPressed(Keyboard::D)) {
                    menuSound.play();
                    Choice = 4;
                }
                if (Keyboard::isKeyPressed(Keyboard::Y) && Choice > 0) {
                    menuSound.play();
                    prologue = false;
                }
            }

            if (Choice == 1) {
                bullets += 20;
            }
            else if (Choice == 2) {
                barricadeDamage += 1;
            }
            else if (Choice == 3) {
                zombieCount -= 15;

            }

                //all the variables for the gameplay that are relevant and will be reset when the game is over
                int zombieSpawnTime = 3000;
                background.setColor(Color(100, 75, 60));
                background.setScale(4, 3);
                World world(Vector2f(0, 0));
                bool shooting(false);
                playerstatus = "alive";
                score = 0;

                //loading the texture of the player, setting its size, and its position
                PhysicsSprite& player = *new PhysicsSprite();
                Texture playerTexture;
                Vector2f size = player.getSize();
                loadTexture(playerTexture, playerSpriteFile);
                player.setTexture(playerTexture);
                player.setCenter(Vector2f(400, 300));

                //barricadetextures and setting up for that
                PhysicsSprite& barricade = *new PhysicsSprite();
                Texture barricadeTexture;
                Vector2f barriersize = Vector2f(barricade.getSize().x + 100, barricade.getSize().y + 100);
                loadTexture(barricadeTexture, barricadeSpriteFile);
                barricade.setTexture(barricadeTexture);
                barricade.setCenter(Vector2f(350, 250));
                barricade.setScale(2, 2);

                //loading the bullet. defaults shooting to false so that it's not constantly firing 
                PhysicsSprite bullet;
                Texture bulletTexture;

                //this is a whole lot of of stuff but it's really just parameters setting up the environment
                    //border top
                PhysicsRectangle top;
                top.setSize(Vector2f(800, 10));
                top.setCenter(Vector2f(400, 5));
                top.setStatic(true);
                world.AddPhysicsBody(top);

                //border right
                PhysicsRectangle right;
                right.setSize(Vector2f(10, 600));
                right.setCenter(Vector2f(795, 300));
                right.setStatic(true);
                right.setFillColor(Color(255, 255, 255));
                world.AddPhysicsBody(right);

                //border left
                PhysicsRectangle left;
                left.setSize(Vector2f(20, 600));
                left.setCenter(Vector2f(0, 300));
                left.setStatic(true);
                left.setFillColor(Color(255, 255, 255));

                //border right
                PhysicsRectangle down;
                down.setSize(Vector2f(800, 10));
                down.setCenter(Vector2f(400, 600));
                down.setStatic(true);
                down.setFillColor(Color(255, 255, 255));

                //barricadeTop
                PhysicsRectangle barricadeTop;
                barricadeTop.setSize(Vector2f(100, 30));
                barricadeTop.setCenter(Vector2f(400, 200));
                barricadeTop.setStatic(true);
                barricadeTop.setFillColor(Color(0, 0, 0, 255));
                //barricadeBottom
                PhysicsRectangle barricadeBottom;
                barricadeBottom.setSize(Vector2f(100, 30));
                barricadeBottom.setCenter(Vector2f(400, 400));
                barricadeBottom.setStatic(true);
                barricadeBottom.setFillColor(Color(0, 0, 0, 255));
                //BarricadeLeft
                PhysicsRectangle barricadeLeft;
                barricadeLeft.setSize(Vector2f(30, 100));
                barricadeLeft.setCenter(Vector2f(500, 300));
                barricadeLeft.setStatic(true);
                barricadeLeft.setFillColor(Color(0, 0, 0, 255));
                //barricadeRight
                PhysicsRectangle barricadeRight;
                barricadeRight.setSize(Vector2f(30, 100));
                barricadeRight.setCenter(Vector2f(300, 300));
                barricadeRight.setStatic(true);
                barricadeRight.setFillColor(Color(0, 0, 0, 255));

                //Adding all elements to environemnt
                world.AddPhysicsBody(down);
                world.AddPhysicsBody(top);
                world.AddPhysicsBody(right);
                world.AddPhysicsBody(left);
                world.AddPhysicsBody(barricadeTop);
                world.AddPhysicsBody(barricadeBottom);
                world.AddPhysicsBody(barricadeLeft);
                world.AddPhysicsBody(barricadeRight);
                world.AddPhysicsBody(player);

                backgroundImageFile = "background.png";
                loadTexture(backgroundTexture, backgroundImageFile);
                Image backgroundImage = backgroundTexture.copyToImage();

                //first zombie spawn!!
                PhysicsShapeList<PhysicsSprite> zombies;

                Texture zombieTexture;
                loadTexture(zombieTexture, ("zombie.png"));
                PhysicsSprite& zombie = zombies.Create(); // <-- creates a new instance of the zombie
                hordeScream.play();


                //clock stuff relating to ticks
                Clock clock;
                Time lastTime(clock.getElapsedTime());
                Time currentTime(lastTime);
                long zombieMS(0);


                while ((bullets > 0 || gunHoistered) && barricadeDamage > 0 && playerstatus == "alive" && zombieCount > 0) {

                    window.clear();
                    shooting = false;
                    currentTime = clock.getElapsedTime();
                    Time deltaTime = currentTime - lastTime;
                    long deltaMS = deltaTime.asMilliseconds();


                    if (deltaMS > 9) {
                        //this basically checks every tick or so to see if the zombie has bumped into the player or a bullet. later on there are checks to see if it's run into one of the barricades
                        zombie.onCollision =
                            [&gunHoistered, &world, &bullet, &zombie, &zombies, &score, &player, &zombieDeathSound, &barricadeDamage, &playerstatus, &zombieCount]
                            (PhysicsBodyCollisionResult result) {

                            //kills the zombie if shot
                            if (result.object2 == bullet && !gunHoistered) {
                                zombieDeathSound.play();
                                gunHoistered = true;
                                world.RemovePhysicsBody(bullet);
                                world.RemovePhysicsBody(zombie);
                                zombies.Remove(zombie);
                                zombieCount -= 1;
                                score += 30;
                            }
                            //kills the player if they touch the zombie
                            else if (result.object2 == player) {
                                zombieDeathSound.play();
                                world.RemovePhysicsBody(zombie);
                                barricadeDamage = 0;
                                zombies.Remove(zombie);
                                playingGame = false;
                                playerstatus = "dead";
                            }

                            };


                        zombieMS = zombieMS + deltaMS;  //increment our zombie counter
                        lastTime = currentTime;

                        movePlayer(player, deltaMS, playerSpriteFile, bulletSpriteFile);
                        loadTexture(playerTexture, playerSpriteFile);

                        //when player hits space.
                        if (Keyboard::isKeyPressed(Keyboard::Space) &&
                            gunHoistered && !shooting) {
                            shooting = true;
                            gunshot.play();
                            gunHoistered = false;
                            bullets = bullets - 1;
                            bullet.setCenter(Vector2f(player.getCenter().x + 10, player.getCenter().y + 10));

                            if (playerSpriteFile == "survivor.png") {
                                bullet.setVelocity(Vector2f(1, 0));
                            }
                            else if (playerSpriteFile == "survivorup.png") {
                                bullet.setVelocity(Vector2f(0, -1));
                                bullet.setCenter(Vector2f(bullet.getCenter().x, bullet.getCenter().y - 20));
                            }
                            else if (playerSpriteFile == "survivordown.png") {
                                bullet.setVelocity(Vector2f(0, 1));
                            }
                            else if (playerSpriteFile == "survivorleft.png") {
                                bullet.setVelocity(Vector2f(-1, 0));
                            }
                            world.AddPhysicsBody(bullet);
                            loadTexture(bulletTexture, bulletSpriteFile);
                            bullet.setTexture(bulletTexture);
                        }

                        top.onCollision =
                            [&world, &bullet, &gunHoistered](PhysicsBodyCollisionResult result) {
                            if (result.object2 == bullet) {
                                world.RemovePhysicsBody(bullet);
                                gunHoistered = true;
                            }
                            };

                        down.onCollision =
                            [&world, &bullet, &gunHoistered](PhysicsBodyCollisionResult result) {
                            if (result.object2 == bullet) {
                                world.RemovePhysicsBody(bullet);
                                gunHoistered = true;
                            }
                            };
                        left.onCollision =
                            [&world, &bullet, &gunHoistered](PhysicsBodyCollisionResult result) {
                            if (result.object2 == bullet) {
                                world.RemovePhysicsBody(bullet);
                                gunHoistered = true;
                            }
                            };

                        right.onCollision =
                            [&world, &bullet, &gunHoistered](PhysicsBodyCollisionResult result) {
                            if (result.object2 == bullet) {
                                world.RemovePhysicsBody(bullet);
                                gunHoistered = true;
                            }
                            };

                        if (zombieMS > zombieSpawnTime) { //2000 MS is 2 seconds. Spawns a zombie every 3.795 seconds.
                            zombieMS = 0;
                            float randomSpeed = .15 + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (.35 - .15)));
                            int randomSpawn = rand() % ((4 - 1) + 1) + 1;
                            Vector2f spawnCoords(0, 0);
                            PhysicsSprite& zombie = zombies.Create(); // <-- creates a new instance of the zombie

                            if (randomSpawn == 1) {
                                //spawns on the right
                                spawnCoords = Vector2f(0, 300);
                                zombie.setVelocity(Vector2f(randomSpeed, 0));
                            }
                            else if (randomSpawn == 2) {
                                //spawns on the left
                                zombie.setVelocity(Vector2f(-randomSpeed, 0));
                                spawnCoords = Vector2f(700, 300);
                            }
                            else if (randomSpawn == 3) {
                                //spawns above the player
                                zombie.setVelocity(Vector2f(0, randomSpeed));
                                spawnCoords = Vector2f(400, 20);
                            }
                            else if (randomSpawn == 4) {
                                //spawns below the player
                                zombie.setVelocity(Vector2f(0, randomSpeed));
                                spawnCoords = Vector2f(400, 500);
                            }

                            zombie.setTexture(zombieTexture);
                            zombie.setSize(Vector2f(50, 50));
                            zombie.setCenter(spawnCoords);
                            zombieSpawn.play();
                            world.AddPhysicsBody(zombie);
                            //setting parameters and movement of the zombie

                        //Collision check for newly spawned zombies. This is the main checker for like everything related to zombie collision and the like
                            zombie.onCollision =
                                [&gunHoistered, &world, &bullet, &zombie, &zombies, &score, &player, &zombieDeathSound, &barricadeTop, &barricadeBottom, &barricadeLeft, &barricadeRight,
                                &barricade, &barricadeTexture, &barricadeSpriteFile, &barricadeDamage, &playerstatus, &zombieCount]
                                (PhysicsBodyCollisionResult result) {

                                //kills the zombie if they are shot
                                if (result.object2 == bullet && !gunHoistered) {
                                    zombieDeathSound.play();
                                    gunHoistered = true;
                                    world.RemovePhysicsBody(bullet);
                                    world.RemovePhysicsBody(zombie);
                                    zombies.Remove(zombie);
                                    zombieCount -= 1;
                                    score += 30;
                                }
                                else if (result.object2 == barricadeTop) {
                                    zombieDeathSound.play();
                                    world.RemovePhysicsBody(zombie);
                                    zombies.Remove(zombie);
                                    if (barricadeDamage == 2) {
                                        barricadeSpriteFile = "barricadesdamaged1.png";
                                    }
                                    else if (barricadeDamage == 1) {
                                        barricadeSpriteFile = "barricadesdamaged2.png";
                                    }
                                    loadTexture(barricadeTexture, barricadeSpriteFile);
                                    barricade.setTexture(barricadeTexture);
                                    zombieCount -= 1;
                                    barricadeDamage -= 1;
                                    score -= 10;
                                }
                                else if (result.object2 == barricadeBottom) {
                                    zombieDeathSound.play();
                                    world.RemovePhysicsBody(zombie);
                                    zombies.Remove(zombie);
                                    barricadeDamage -= 1;
                                    if (barricadeDamage == 2) {
                                        barricadeSpriteFile = "barricadesdamaged1.png";
                                    }
                                    else if (barricadeDamage == 1) {
                                        barricadeSpriteFile = "barricadesdamaged2.png";
                                    }
                                    zombieCount -= 1;
                                    loadTexture(barricadeTexture, barricadeSpriteFile);
                                    barricade.setTexture(barricadeTexture);
                                    score -= 10;
                                }
                                else if (result.object2 == barricadeLeft) {
                                    zombieDeathSound.play();
                                    world.RemovePhysicsBody(zombie);
                                    zombies.Remove(zombie);
                                    barricadeDamage -= 1;
                                    if (barricadeDamage == 2) {
                                        barricadeSpriteFile = "barricadesdamaged1.png";
                                    }
                                    else if (barricadeDamage == 1) {
                                        barricadeSpriteFile = "barricadesdamaged2.png";
                                    }
                                    zombieCount -= 1;
                                    loadTexture(barricadeTexture, barricadeSpriteFile);
                                    barricade.setTexture(barricadeTexture);
                                    score -= 10;
                                }
                                else if (result.object2 == barricadeRight) {
                                    zombieDeathSound.play();
                                    world.RemovePhysicsBody(zombie);
                                    zombies.Remove(zombie);
                                    barricadeDamage -= 1;
                                    if (barricadeDamage == 2) {
                                        barricadeSpriteFile = "barricadesdamaged1.png";
                                    }
                                    else if (barricadeDamage == 1) {
                                        barricadeSpriteFile = "barricadesdamaged2.png";
                                    }
                                    zombieCount -= 1;
                                    loadTexture(barricadeTexture, barricadeSpriteFile);
                                    barricade.setTexture(barricadeTexture);
                                    score -= 10;
                                }
                                else if (result.object2 == player) {
                                    zombieDeathSound.play();
                                    world.RemovePhysicsBody(zombie);
                                    zombies.Remove(zombie);
                                    playingGame = false;
                                    playerstatus = "dead";
                                }
                                };
                            zombieSpawnTime -= 50;
                        }

                        barricadeTop.onCollision =
                            [&gunHoistered, &world, &bullet, &zombie, &zombies, &score, &player, &zombieDeathSound, &barricadeSpriteFile, &barricadeTexture, &barricade, &barricadeDamage]
                            (PhysicsBodyCollisionResult result) {
                            if (result.object2 == zombie) {
                                zombieDeathSound.play();
                                world.RemovePhysicsBody(zombie);
                                zombies.Remove(zombie);
                                barricadeDamage -= 1;
                                if (barricadeDamage == 1) {
                                    barricadeSpriteFile = "barricadesdamaged1.png";
                                }
                                else if (barricadeDamage == 2) {
                                    barricadeSpriteFile = "barricadesdamaged2.png";
                                }
                                loadTexture(barricadeTexture, barricadeSpriteFile);
                                barricade.setTexture(barricadeTexture);
                            }
                            else if (result.object2 == bullet) {
                                Vector2f currentCenter = bullet.getCenter();
                                currentCenter.y -= 30;
                                bullet.setCenter(currentCenter);
                            }
                            };
                        //Bottomhalf barricade
                        barricadeBottom.onCollision =
                            [&gunHoistered, &world, &bullet, &zombie, &zombies, &score, &player, &zombieDeathSound, &barricadeSpriteFile, &barricadeTexture, &barricade, &playerSpriteFile, &barricadeDamage]
                            (PhysicsBodyCollisionResult result) {
                            if (result.object2 == zombie) {
                                zombieDeathSound.play();
                                world.RemovePhysicsBody(zombie);
                                zombies.Remove(zombie);
                                barricadeDamage -= 1;
                                if (barricadeDamage == 2) {
                                    barricadeSpriteFile = "barricadesdamaged1.png";
                                }
                                else if (barricadeDamage == 1) {
                                    barricadeSpriteFile = "barricadesdamaged2.png";
                                }
                                loadTexture(barricadeTexture, barricadeSpriteFile);
                                barricade.setTexture(barricadeTexture);

                            }
                            else if (result.object2 == bullet) {
                                Vector2f currentCenter = bullet.getCenter();
                                currentCenter.y += 30;
                                bullet.setCenter(currentCenter);
                            }

                            };
                        barricadeLeft.onCollision =
                            [&gunHoistered, &world, &bullet, &zombie, &zombies, &score, &player, &zombieDeathSound, &barricadeSpriteFile, &barricadeTexture, &barricade, &barricadeDamage]
                            (PhysicsBodyCollisionResult result) {
                            if (result.object2 == zombie) {
                                zombieDeathSound.play();
                                world.RemovePhysicsBody(zombie);
                                zombies.Remove(zombie);
                                barricadeDamage -= 1;
                                if (barricadeDamage == 1) {
                                    barricadeSpriteFile = "barricadesdamaged1.png";
                                }
                                else if (barricadeDamage == 2) {
                                    barricadeSpriteFile = "barricadesdamaged2.png";
                                }
                                loadTexture(barricadeTexture, barricadeSpriteFile);
                                barricade.setTexture(barricadeTexture);

                            }
                            else if (result.object2 == bullet) {
                                Vector2f currentCenter = bullet.getCenter();
                                currentCenter.x += 30;
                                bullet.setCenter(currentCenter);
                            }
                            };
                        barricadeRight.onCollision =
                            [&gunHoistered, &world, &bullet, &zombie, &zombies, &score, &player, &zombieDeathSound, &barricadeSpriteFile, &barricadeTexture, &barricade, &barricadeDamage]
                            (PhysicsBodyCollisionResult result) {
                            if (result.object2 == zombie) {
                                zombieDeathSound.play();
                                world.RemovePhysicsBody(zombie);
                                zombies.Remove(zombie);
                                barricadeDamage -= 1;
                                if (barricadeDamage == 2) {
                                    barricadeSpriteFile = "barricadesdamaged1.png";
                                }
                                else if (barricadeDamage == 1) {
                                    barricadeSpriteFile = "barricadesdamaged2.png";
                                }
                                loadTexture(barricadeTexture, barricadeSpriteFile);
                                barricade.setTexture(barricadeTexture);

                            }
                            else if (result.object2 == bullet) {
                                Vector2f currentCenter = bullet.getCenter();
                                currentCenter.x -= 30;
                                bullet.setCenter(currentCenter);
                            }
                            };
                        window.draw(background);
                        world.UpdatePhysics(deltaMS);
                        zombies.DoRemovals();
                        for (PhysicsShape& zombie : zombies) {
                            window.draw((PhysicsSprite&)zombie);
                        }
                        if (!gunHoistered) {
                            shooting = true;
                            window.draw(bullet);
                        }

                        //drawing everything on screen again
                        Text scoreText;
                        scoreText.setString("Score: " + to_string(score));
                        scoreText.setFont(fnt);
                        scoreText.setFillColor(Color(255, 255, 0));
                        scoreText.setCharacterSize(20);
                        scoreText.setPosition(Vector2f(25, 30));

                        Text zombiesLeft;
                        zombiesLeft.setString("Zombies left: " + to_string(zombieCount));
                        zombiesLeft.setFont(fnt);
                        zombiesLeft.setCharacterSize(20);
                        zombiesLeft.setPosition(Vector2f(25, 500));

                        Text bulletCountText;
                        bulletCountText.setString("Bullets: " + to_string(bullets));
                        bulletCountText.setFont(fnt);
                        bulletCountText.setCharacterSize(20);
                        bulletCountText.setPosition(Vector2f(775 - GetTextSize(bulletCountText).x, 500));

                        Text barrierDamageText;
                        Color barricadeDamageColor(255, 255, 255);
                        if (barricadeDamage == 2) {
                            barricadeDamageColor = Color(255, 200, 0);
                        }
                        else if (barricadeDamage == 1) {
                            barricadeDamageColor = Color(255, 0, 0);
                        }
                        barrierDamageText.setFillColor(barricadeDamageColor);
                        barrierDamageText.setString("Barrier Health: " + to_string(barricadeDamage));
                        barrierDamageText.setFont(fnt);
                        barrierDamageText.setCharacterSize(20);
                        barrierDamageText.setPosition(Vector2f(625, 30));

                        //drawing commands to get everything on the screen
                        window.draw(bulletCountText);
                        window.draw(barrierDamageText);
                        window.draw(scoreText);
                        window.draw(zombiesLeft);

                        window.draw(player);
                        for (PhysicsShape& zombie : zombies) {
                            window.draw((PhysicsSprite&)zombie);
                        }

                        window.draw(down);
                        window.draw(top);
                        window.draw(left);
                        window.draw(right);
                        window.draw(barricadeTop);
                        window.draw(barricadeBottom);
                        window.draw(barricadeLeft);
                        window.draw(barricadeRight);
                        window.draw(barricade);


                        //world.VisualizeAllBounds(window);
                        window.display();
                    }
                    if (zombieCount == 0) {
                        playerstatus = "survived";
                    }
                    else if (zombieCount == 0 && bullets == 0) {
                        playerstatus = "survived";
                    }
                    else if (bullets == 0 || barricadeDamage == 0) {
                        playerstatus = "dead";
                    }

                }
                //shows the last screen when there are no more arrows to fire
                window.clear(); // this is needed to see the last frame
                bool endScreen = true;
                playingGame = false;
                barricadeDamage = 0;
                gunHoistered = true;
                bullets = 10;

                Text gameOverText;
                Text repeat;
                Text YN;
                Text finalScoreText;

                cout << playerstatus;

                if (playerstatus == "survived") {
                    gameOverText.setString("You survived!");
                    gameOverText.setFillColor(Color(255, 255, 0));
                    repeat.setString("You managed to ward off the undead successfully \nuntil morning.");
                    finalScoreText.setString("Final Score: " + to_string(score));
                    
                }
                else {
                    gameOverText.setString("You are dead.");
                    gameOverText.setFillColor(Color(255, 0, 0));
                    repeat.setString("You were not able to hold down the fort of your barricade\n and survive hoard night. You have failed.");

                }
                repeat.setFont(fnt);
                gameOverText.setFont(fnt);
                YN.setFont(fnt);
                finalScoreText.setFont(fnt);

                YN.setString("\n(Press Y to return to the main menu, or N to quit.)");
                size = GetTextSize(gameOverText);
                gameOverText.setPosition(400 - (size.x / 2), 200 - (size.y / 2));
                size = GetTextSize(repeat);
                repeat.setPosition(400 - (size.x / 2), 350 - (size.y / 2));
                size = GetTextSize(finalScoreText);
                finalScoreText.setPosition(400 - (size.x / 2), 250 - (size.y / 2));
                size = GetTextSize(YN);
                YN.setPosition(400 - (size.x / 2), 400 - (size.y / 2));



                window.draw(finalScoreText);
                window.draw(gameOverText);
                window.draw(repeat);
                window.draw(YN);

                window.display();
                //option to reset game
                while (endScreen) {
                    if (Keyboard::isKeyPressed(Keyboard::Y)) {
                        barricadeSpriteFile = "barricadesfull.png";
                        endScreen = false;
                        mainMenu = true;
                        window.clear();

                    }
                    if (Keyboard::isKeyPressed(Keyboard::N)) {
                        return (0);
                    }
                }

            }
        }
    }
