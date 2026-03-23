# ☑️ War (Card game)
This is my first "major" project in C++, it took roughly 6 hours of dedicated work and was completed as part of an evaluation as I'm currently doing a one month test to see how my skills can improve in C++. This was the very first project, made before the month started and it uses vectors to store, shuffle and access cards with different variables attached to them alongside some confusing while-loops that actually represents the game engine.

## ❇️Features
- **User-defined playback speed**: We simply ask the user for playback speed, give the variable the user input and nest it inside a this_thread::sleep_for to make the thread wait before continuing the program after a turn.
- **Statistics after game**: Every battle and flipped card is logged alongside who won and shown at the end of the game.
- **Vectors**: Dynamic arrays, commonly referred to as vectors used for storing cards which optimizes the game for memory usage.
- **Simple game logic**: The code suprisingly contains some while loops and if else statements to run the actual logic of the game and decide who wins.

#### This project was made entirely in C++ with these following libraries: iostream, vector, algorithm, random, chrono, thread

## 🤔The Process 

In the very start I struggled on how I'd get the actual game to work, I knew that in 6 hours time the bare minimum needed was a workign game.
If I had a lack of features, basic UI design, nothing mattered as long as it worked. Luckily I remember watching a C++ basics video which referenced vectors.
I decided to use those for storing cards as the amount of cards needed to be stored is always dynamic in a card game.
After polishing the logic behind basic programming concepts, some thinking and googling game rules I got into thinking of features.
What first struck my mind was playback speed so you could actually watch at your own tempo, this was added with this_thread::sleep_for and an input variable.
Lastly what I got to add before the time ran out was a section at the end of the game which displays all the stats.

## 📚My takeaways 

My main takeaway from this project was reinforcing my syntax in C++ and architecture.

I also learnt how to make a thread sleep as a way to pause the code, this will be extremely useful down the line in multithreaded applications.

The time crunch element meant I had to rather have a super basic idea instead of difficult one and add features later instead of shooting myself in the foot not getting done on time.

## 🚀Running the project 

1. Install the WarGame.cpp file alongside C++ on your code editor and run the file there.

## 🍿Video
