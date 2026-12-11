
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cstdio>
using namespace std;

const int MAX_ANIMALS = 50;

// ANIMAL CLASS
// Stores each animal's species, gender, and age.
class Animal
{
public:
    string animalType;
    string animalGender;
    int animalAge;

    // Create a new animal
    Animal(string type, string gender, int age)
    {
        animalType = type;
        animalGender = gender;
        animalAge = age;
    }
};

// ARK CLASS
// Manages the animals, monthly events, saved game, and game rules.
class Ark
{
private:
    vector<Animal> animalList;
    int currentMonth;

public:

    // GAME SETUP
    // Starts the game with one male and one female of each species.
    Ark()
    {
        currentMonth = 0;

        string animalTypes[] = {
            "Cat", "Dog", "Goldfish",
            "Shark", "Eagle", "Parakeet"
        };

        // Create one male and one female of each species
        for (string type : animalTypes)
        {
            animalList.push_back(Animal(type, "Male", 0));
            animalList.push_back(Animal(type, "Female", 0));
        }
    }

    // REPRODUCTION RULES
    // Returns how many months each species needs before reproducing.
    int getBirthTime(string animalType)
    {
        if (animalType == "Cat" || animalType == "Dog")
            return 12;

        else if (animalType == "Goldfish" ||
            animalType == "Shark")
            return 6;

        else if (animalType == "Eagle" ||
            animalType == "Parakeet")
            return 9;

        return 0;
    }

    // ANIMAL INFORMATION
    // Displays every animal currently living on the ark.
    void checkInventory()
    {
        cout << "\n----- ANIMAL INVENTORY -----\n";

        for (int i = 0; i < animalList.size(); i++)
        {
            cout << "Animal #" << i + 1 << ": ";
            cout << "I am a " << animalList[i].animalGender;
            cout << " " << animalList[i].animalType;
            cout << ", " << animalList[i].animalAge;
            cout << " months old." << endl;
        }

        cout << "\nTotal animals: " << animalList.size() << endl;
    }

    // POPULATION SUMMARY
    // Counts and displays how many animals belong to each species.
    void showPopulation()
    {
        string animalTypes[] = {
            "Cat", "Dog", "Goldfish",
            "Shark", "Eagle", "Parakeet"
        };

        cout << "\n----- ANIMAL POPULATION -----\n";

        for (string type : animalTypes)
        {
            int totalAnimals = 0;

            for (Animal a : animalList)
            {
                if (a.animalType == type)
                    totalAnimals++;
            }

            cout << type << ": " << totalAnimals << endl;
        }

        cout << "Total animals: " << animalList.size() << endl;
    }

    // REPRODUCTION CHECK
    // Makes sure every species has at least one male and one female.
    bool canAnimalsReproduce()
    {
        string animalTypes[] = {
            "Cat", "Dog", "Goldfish",
            "Shark", "Eagle", "Parakeet"
        };

        for (string type : animalTypes)
        {
            bool maleFound = false;
            bool femaleFound = false;

            for (Animal a : animalList)
            {
                if (a.animalType == type)
                {
                    if (a.animalGender == "Male")
                        maleFound = true;

                    if (a.animalGender == "Female")
                        femaleFound = true;
                }
            }

            if (!maleFound || !femaleFound)
                return false;
        }

        return true;
    }

    // EXTINCTION CHECK
    // Checks whether at least one animal remains from every species.
    bool checkExtinction()
    {
        string animalTypes[] = {
            "Cat", "Dog", "Goldfish",
            "Shark", "Eagle", "Parakeet"
        };

        for (string type : animalTypes)
        {
            bool animalFound = false;

            for (Animal a : animalList)
            {
                if (a.animalType == type)
                    animalFound = true;
            }

            if (!animalFound)
                return true;
        }

        return false;
    }

    // MONTHLY UPDATE
    // Ages the animals, adds newborns when possible, and handles deaths.
    void nextMonth()
    {
        currentMonth++;

        // Increase the age of every animal
        for (Animal& a : animalList)
        {
            a.animalAge++;
        }

        // Check which female animals are ready to give birth
        int oldAnimalCount = animalList.size();

        for (int i = 0; i < oldAnimalCount; i++)
        {
            int birthTime = getBirthTime(animalList[i].animalType);

            if (animalList[i].animalGender == "Female" &&
                animalList[i].animalAge > 0 &&
                animalList[i].animalAge % birthTime == 0)
            {
                // Do not exceed the ark capacity
                if (animalList.size() < MAX_ANIMALS)
                {
                    string babyGender;
                    string babyType = animalList[i].animalType;

                    // Randomly choose the baby's gender
                    if (rand() % 2 == 0)
                        babyGender = "Male";
                    else
                        babyGender = "Female";

                    animalList.push_back(
                        Animal(babyType, babyGender, 0)
                    );

                    cout << babyType << " had a baby!" << endl;
                }
            }
        }

        // Each animal has a 1% chance of dying each month
        for (int i = (int)animalList.size() - 1; i >= 0; i--)
        {
            if (rand() % 100 == 0)
            {
                cout << animalList[i].animalType
                    << " has died." << endl;

                animalList.erase(animalList.begin() + i);
            }
        }

        cout << "\nMonth " << currentMonth << " completed!" << endl;
    }

    // SAVE GAME
    // Writes the current month and animal information to a text file.
    void saveGame()
    {
        ofstream file("ark_save.txt");

        if (!file)
        {
            cout << "Unable to save the game." << endl;
            return;
        }

        file << currentMonth << endl;
        file << animalList.size() << endl;

        for (Animal a : animalList)
        {
            file << a.animalType << " "
                << a.animalGender << " "
                << a.animalAge << endl;
        }

        file.close();

        cout << "Game saved successfully!" << endl;
    }

    // LOAD GAME
    // Reads saved information and checks that the saved game is valid.
    bool loadGame()
    {
        ifstream file("ark_save.txt");

        if (!file)
        {
            cout << "No saved game found." << endl;
            return false;
        }

        int savedMonth;
        int totalAnimals;

        // Check the saved game information
        if (!(file >> savedMonth >> totalAnimals) ||
            savedMonth < 0 || savedMonth >= 36 ||
            totalAnimals < 0 || totalAnimals > MAX_ANIMALS)
        {
            file.close();
            cout << "This saved game is invalid or finished."
                << endl;
            remove("ark_save.txt");
            return false;
        }

        vector<Animal> savedAnimals;

        // Read the saved animals
        for (int i = 0; i < totalAnimals; i++)
        {
            string type, gender;
            int age;

            if (!(file >> type >> gender >> age))
            {
                file.close();
                cout << "Invalid save file." << endl;
                return false;
            }

            if (getBirthTime(type) == 0 ||
                (gender != "Male" && gender != "Female") ||
                age < 0)
            {
                file.close();
                cout << "Invalid save file." << endl;
                return false;
            }

            savedAnimals.push_back(Animal(type, gender, age));
        }

        file.close();

        // Check if the saved game was already over
        vector<Animal> oldAnimals = animalList;
        int oldMonth = currentMonth;

        animalList = savedAnimals;
        currentMonth = savedMonth;

        if (checkExtinction() || !canAnimalsReproduce())
        {
            cout << "This saved game is already over." << endl;

            animalList = oldAnimals;
            currentMonth = oldMonth;

            remove("ark_save.txt");
            return false;
        }

        cout << "Game loaded successfully!" << endl;
        return true;
    }

    // GAME-OVER CHECK
    // Ends the game if a species is extinct or cannot reproduce.
    bool gameOver()
    {
        if (checkExtinction())
        {
            cout << "\nGAME OVER! A species has become extinct."
                << endl;
            return true;
        }

        if (!canAnimalsReproduce())
        {
            cout << "\nGAME OVER! A species cannot reproduce."
                << endl;
            return true;
        }

        return false;
    }

    // WINNING CONDITION
    // Checks whether the player has survived the required 36 months.
    bool gameWon()
    {
        if (currentMonth >= 36)
        {
            cout << "\nCongratulations!" << endl;
            cout << "You survived 36 months on the ark!" << endl;

            showPopulation();
            return true;
        }

        return false;
    }

    // End the game and remove the old save file
    void endGame()
    {
        remove("ark_save.txt");
    }

    // MAIN GAME MENU
    // Shows the available choices and runs the selected game action.
    void showMenu()
    {
        int menuChoice;

        do
        {
            cout << "\nYou have been on the ark for "
                << currentMonth << " months." << endl;

            cout << "\nWould you like to:";
            cout << "\n1 - Let another month pass";
            cout << "\n2 - Check inventory";
            cout << "\n3 - Quit";

            cout << "\n\nEnter your choice: ";
            cin >> menuChoice;

            switch (menuChoice)
            {
            case 1:
                nextMonth();

                // Check if the game has ended
                if (gameOver())
                {
                    endGame();
                    return;
                }

                // Check if the player has won
                if (gameWon())
                {
                    endGame();
                    return;
                }

                // Save the game if it is still active
                saveGame();
                break;

            case 2:
                checkInventory();
                break;

            case 3:
                saveGame();
                cout << "\nThanks for playing!" << endl;
                break;

            default:
                cout << "\nInvalid choice. Please try again."
                    << endl;
            }

        } while (menuChoice != 3);
    }
};

// PROGRAM START
// Sets up the game, offers to load a saved game, and opens the menu.
int main()
{
    // Initialize the random number generator
    srand(time(0));

    Ark myArk;

    // Check if a saved game exists
    ifstream savedFile("ark_save.txt");

    if (savedFile.good())
    {
        savedFile.close();

        char answer;

        cout << "A saved game was found." << endl;
        cout << "Would you like to continue? (Y/N): ";
        cin >> answer;

        if (answer == 'Y' || answer == 'y')
        {
            if (!myArk.loadGame())
            {
                cout << "Starting a new game!" << endl;
                myArk = Ark();
            }
        }
        else
        {
            // Start a new game instead
            remove("ark_save.txt");
            myArk = Ark();

            cout << "Starting a new game!" << endl;
        }
    }
    else
    {
        cout << "Starting a new game!" << endl;
    }

    // Start the game menu
    myArk.showMenu();

    return 0;
}
