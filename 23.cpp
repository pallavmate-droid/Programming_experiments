#include <iostream>
#include <string>
using namespace std;

// Structure of BST Node
struct Node
{
    string city;
    int population;
    Node *left, *right;
};

// Create a new node
Node* createNode(string city, int population)
{
    Node* newNode = new Node();

    newNode->city = city;
    newNode->population = population;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Add a new city
Node* insert(Node* root, string city, int population)
{
    if (root == NULL)
        return createNode(city, population);

    if (city < root->city)
        root->left = insert(root->left, city, population);

    else if (city > root->city)
        root->right = insert(root->right, city, population);

    else
        cout << "City already exists!\n";

    return root;
}

// Search for a city
Node* search(Node* root, string city)
{
    if (root == NULL || root->city == city)
        return root;

    if (city < root->city)
        return search(root->left, city);

    return search(root->right, city);
}

// Find minimum node
Node* findMin(Node* root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

// Delete a city
Node* deleteCity(Node* root, string city)
{
    if (root == NULL)
        return root;

    if (city < root->city)
        root->left = deleteCity(root->left, city);

    else if (city > root->city)
        root->right = deleteCity(root->right, city);

    else
    {
        if (root->left == NULL)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        else if (root->right == NULL)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->city = temp->city;
        root->population = temp->population;

        root->right = deleteCity(root->right, temp->city);
    }

    return root;
}

// Update population
void updatePopulation(Node* root, string city)
{
    Node* temp = search(root, city);

    if (temp == NULL)
    {
        cout << "City not found!\n";
    }
    else
    {
        cout << "Enter new population: ";
        cin >> temp->population;

        cout << "Population updated successfully!\n";
    }
}

// Display cities in ascending order
void ascending(Node* root)
{
    if (root != NULL)
    {
        ascending(root->left);

        cout << root->city << " - "
             << root->population << endl;

        ascending(root->right);
    }
}

// Display cities in descending order
void descending(Node* root)
{
    if (root != NULL)
    {
        descending(root->right);

        cout << root->city << " - "
             << root->population << endl;

        descending(root->left);
    }
}

// Calculate height of BST
int height(Node* root)
{
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return 1 + max(leftHeight, rightHeight);
}

// Additional Feature: Find city with highest population
void highestPopulation(Node* root)
{
    if (root == NULL)
    {
        cout << "No city records available!\n";
        return;
    }

    static Node* maxCity = NULL;
    static bool firstCall = true;

    if (firstCall)
    {
        maxCity = NULL;
        firstCall = false;
    }

    if (maxCity == NULL || root->population > maxCity->population)
        maxCity = root;

    highestPopulation(root->left);
    highestPopulation(root->right);

    if (root == maxCity)
    {
        cout << "City with Highest Population: "
             << maxCity->city << endl;

        cout << "Population: "
             << maxCity->population << endl;

        maxCity = NULL;
        firstCall = true;
    }
}

int main()
{
    Node* root = NULL;

    int choice, population;
    string city;

    do
    {
        cout << "\n===== CITY DATA MANAGEMENT =====\n";
        cout << "1. Add City\n";
        cout << "2. Delete City\n";
        cout << "3. Update Population\n";
        cout << "4. Display Ascending Order\n";
        cout << "5. Display Descending Order\n";
        cout << "6. Maximum Comparisons\n";
        cout << "7. City with Highest Population\n";
        cout << "8. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        cin.ignore();

        switch (choice)
        {
        case 1:
            cout << "Enter City Name: ";
            getline(cin, city);

            cout << "Enter Population: ";
            cin >> population;

            if (population < 0)
                cout << "Invalid population!\n";
            else
                root = insert(root, city, population);

            break;

        case 2:
            cout << "Enter City Name to Delete: ";
            getline(cin, city);

            if (search(root, city) != NULL)
            {
                root = deleteCity(root, city);
                cout << "City deleted successfully!\n";
            }
            else
                cout << "City not found!\n";

            break;

        case 3:
            cout << "Enter City Name: ";
            getline(cin, city);

            updatePopulation(root, city);
            break;

        case 4:
            cout << "\nCities in Ascending Order:\n";
            ascending(root);
            break;

        case 5:
            cout << "\nCities in Descending Order:\n";
            descending(root);
            break;

        case 6:
            cout << "Maximum Comparisons Required: "
                 << height(root) << endl;
            break;

        case 7:
            highestPopulation(root);
            break;

        case 8:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    return 0;
}