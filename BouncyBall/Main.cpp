#include <SFML/Graphics.hpp>
#include <vector>
#include <map>
#include <random>
#include <chrono>

/*
Created by; Matt Govia

This program is to practice with SFML and add or subtract a bouncy ball that would randomly get faster
or slower everytime it hits a wall and also randomly changes color

user can add or remove balls to be at least 1 with the '-' and '+' keys
*/
const double _MINSPEED = 0.01, _MAXSPEED = 2.0;

void changeBallColor(sf::CircleShape& myBall) {
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 engine(seed);

    std::uniform_int_distribution<int> dist(1, 255);
    int one = dist(engine);
    int two = dist(engine);
    int three = dist(engine);

    myBall.setFillColor(sf::Color(one, two, three));
}

void changeBallSpeed(std::map<sf::CircleShape*, sf::Vector2f>& myBallsAndSpeed ,sf::CircleShape& myBall) {
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 engine(seed);

    std::uniform_real_distribution<float> dista(_MINSPEED, _MAXSPEED);

    std::uniform_real_distribution<float> disto1(.001, .05);
    float one = dista(engine) - disto1(engine);
    float two = dista(engine) - disto1(engine);

    myBallsAndSpeed[&myBall] = sf::Vector2f(one, two);
}

sf::CircleShape* findCollision(sf::CircleShape& movingCircle,
    std::vector<sf::CircleShape*>& obstacles, std::map<sf::CircleShape*, sf::Vector2f> myBallsAndSpeed) {
    
    for (auto& obstacle : obstacles) {

        sf::Vector2f center1 = movingCircle.getPosition() +
            sf::Vector2f(movingCircle.getRadius(), movingCircle.getRadius());
        sf::Vector2f center2 = obstacle->getPosition() +
            sf::Vector2f(obstacle->getRadius(), obstacle->getRadius());

        if (center1 == center2) { continue; }
        float dx = center1.x - center2.x;
        float dy = center1.y - center2.y;
        float distance = std::sqrt(dx * dx + dy * dy);
        float minDistance = movingCircle.getRadius() + obstacle->getRadius();

        if (distance < minDistance) {
            //before returning the obstacle, change both balls' colors and speeds
            changeBallColor(*obstacle);
            changeBallSpeed(myBallsAndSpeed, *obstacle);

            changeBallColor(movingCircle);
            changeBallSpeed(myBallsAndSpeed, movingCircle);
            return obstacle;  // Return pointer to collided obstacle
        }

    }

    return nullptr;  // No collision
}


bool hitBorder(sf::CircleShape& ball, const sf::RenderWindow& window, std::map<sf::CircleShape*, sf::Vector2f> myBallsAndSpeed) {

    float radius = ball.getRadius();
    sf::Vector2f position = ball.getPosition();

    // Get window size
    sf::Vector2u windowSize = window.getSize();
    float windowWidth = static_cast<float>(windowSize.x);
    float windowHeight = static_cast<float>(windowSize.y);

    // Check each border
    bool hitLeft = position.x <= 0;
    bool hitRight = position.x + radius * 2 >= windowWidth;
    bool hitTop = position.y <= 0;
    bool hitBottom = position.y + radius * 2 >= windowHeight;

    if (hitLeft || hitRight || hitTop || hitBottom) {
        changeBallColor(ball);
        changeBallSpeed(myBallsAndSpeed, ball);
    }
    

    return hitLeft || hitRight || hitTop || hitBottom;
}

void removeBallsUntilMain(std::vector<sf::CircleShape>& myBalls) {
    while (myBalls.size() >= 1) {
        myBalls.pop_back();
    }
}

bool isBallInMyBalls(std::vector<sf::CircleShape*> myBalls, sf::CircleShape ballio) {
    for (auto it = myBalls.begin(); it != myBalls.end(); ++it) {
        if ((*(*it)).getPosition() == ballio.getPosition()) {
            return true;
        }
    }
    return false;
}

void addBallToLists(std::map<sf::CircleShape*, sf::Vector2f>& myBallsAndSpeed,
    std::vector<sf::CircleShape*>& myBalls,sf::CircleShape& ballio) {

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 engine(seed);
    
    std::uniform_real_distribution<float> disto(_MINSPEED, _MAXSPEED);
    float one = disto(engine);
    float two = disto(engine);

    
    myBallsAndSpeed.insert(std::make_pair(&ballio, sf::Vector2f(one, two)));    //this will be where ill change the speed part
    myBalls.push_back(&ballio);

}

int main()
{

    //int const minBalls = 1;//, maxBalls = 10;
    
    std::map<sf::CircleShape*, sf::Vector2f> myBallsAndSpeed;
    std::vector<sf::CircleShape*> myBalls;

    sf::RenderWindow window(sf::VideoMode({ 700, 640 }), "Crazy Balls");
    sf::CircleShape mainBall(40.f, 10);
    mainBall.setPosition(sf::Vector2f(100.f, 200.f));


    window.setPosition(sf::Vector2i(400, 30));
    const sf::Font fonto("PIXEARG_.ttf");
    sf::Text text1(fonto);
    text1.setStyle(sf::Text::Regular);
    text1.setCharacterSize(18);
    text1.setFillColor(sf::Color::Black);
    text1.setString("Welcome to Crazy Balls!\nPress 'Up' to add balls\nPress 'Down' to remove balls (up to 1 min)");
    text1.setPosition(sf::Vector2f(10, 10));
    //could also enable or disable ball collision (default will be false)

    const sf::Font font2("PIXEAB__.ttf");
    sf::Text mainStart(font2);
    mainStart.setCharacterSize(20);
    mainStart.setStyle(sf::Text::Bold);     //TODO: make this rainbow like and make it so that user can press on start
    sf::Vector2f centerVector(window.getSize().x / 2, window.getSize().y / 2);
    mainStart.setPosition(centerVector);
    mainStart.setString("START");


    sf::CircleShape circle2(40.f, 10);
    circle2.setPosition(sf::Vector2f(200.f, 198.f));


    sf::CircleShape* coicle;
    addBallToLists(myBallsAndSpeed, myBalls, mainBall);
    while (window.isOpen())
    {

        while (auto event = window.pollEvent()) {  // Processes ALL events
            if (event->is<sf::Event::Closed>())
                window.close();

            if (event->is<sf::Event::KeyPressed>()) {
                const auto* keyEvent = event->getIf<sf::Event::KeyPressed>();
                unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
                std::mt19937 engine(seed);
                if (keyEvent->scancode == sf::Keyboard::Scancode::Down) {
                    //pick and remove a random ball from the list that isnt in the first position
                    if (myBalls.size() <= 1) { continue; }
                    
                    int min = 1;
                    int max = myBalls.size();
                    std::uniform_int_distribution<int> dist(min, max);
                    int random_num = dist(engine);
                    sf::CircleShape* shapo = (&myBalls)->back();

                    myBalls.pop_back();
                    myBallsAndSpeed.erase(shapo);
                }
                if (keyEvent->scancode == sf::Keyboard::Scancode::Up) {
                    //add a ball to the ball list unless the max amount is already selected
                    sf::CircleShape* newCircle = new sf::CircleShape(20.f, 10);
                    (*newCircle).setPosition(sf::Vector2f(200.f, 198.f));

                    if (!isBallInMyBalls(myBalls, *newCircle)) {
                        //for here, there is the chance that spawning in spawns on or in a ball, if this happens, then try again?
                        while (findCollision(*newCircle, myBalls, myBallsAndSpeed) != nullptr) {
                            //find a new position to spawn the ball
                            sf::Vector2u weee = window.getSize();
                            int min = 30;       //max size a ball will be will be 30
                            int max = window.getSize().x;
                            std::uniform_int_distribution<int> dist(min, max);
                            float randomX = dist(engine);

                            max = window.getSize().y;
                            std::uniform_int_distribution<int> dist2(min, max);
                            float randomY = dist2(engine);

                            (*newCircle).setPosition(sf::Vector2f(randomX, randomY));

                        }
                        if (!isBallInMyBalls(myBalls, *newCircle)) {
                            addBallToLists(myBallsAndSpeed, myBalls, *newCircle);
                        }
                        
                    }
                }
            }
        }
        
        
        



        for (auto& it : myBallsAndSpeed) {
            sf::CircleShape* myBall = it.first;
            sf::Vector2f ballPosition = myBall->getPosition();
            sf::Vector2f& ballSpeed = it.second;


            sf::Vector2f tempPosition = ballPosition;

            ballPosition.x += ballSpeed.x;
            ballPosition.y += ballSpeed.y;
            myBall->setPosition(ballPosition);

            // Check collision at new position
            bool collision = findCollision(*myBall, myBalls, myBallsAndSpeed) || hitBorder(*myBall, window, myBallsAndSpeed);

            if (collision) {
                myBall->setPosition(tempPosition);

                // X
                sf::Vector2f xTestPos = tempPosition;
                xTestPos.x += ballSpeed.x;
                myBall->setPosition(xTestPos);
                bool xCollision = findCollision(*myBall, myBalls, myBallsAndSpeed) || hitBorder(*myBall, window, myBallsAndSpeed);

                // Y 
                myBall->setPosition(tempPosition);
                sf::Vector2f yTestPos = tempPosition;
                yTestPos.y += ballSpeed.y;
                myBall->setPosition(yTestPos);
                bool yCollision = findCollision(*myBall, myBalls, myBallsAndSpeed) || hitBorder(*myBall, window, myBallsAndSpeed);


                myBall->setPosition(tempPosition);
                if (xCollision) ballSpeed.x = -ballSpeed.x;
                if (yCollision) ballSpeed.y = -ballSpeed.y;

                myBall->setPosition(tempPosition + ballSpeed);
            }
        }




        // std::vector<sf::CircleShape*>* myBalls;
         /*myBalls->push_back(&mainBall);
         myBalls->push_back(&circle2);*/
         //sf::CircleShape* coicle = findCollision(mainBall, *myBalls);

        window.clear(sf::Color::Yellow);

        window.draw(text1);
        for (sf::CircleShape* shapo : myBalls) {
            window.draw((*shapo));
        }
        window.display();
    }

    return 0;
}