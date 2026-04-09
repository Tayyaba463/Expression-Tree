#include <iostream>
using namespace std;

struct ETNode
{
    string data;
    ETNode* left;
    ETNode* right;
};

ETNode* root = NULL;

// -------- PRECEDENCE --------
int precedence (string ch)
{
    if (ch == "*" || ch == "/" || ch == "%") 
    {
        return 5;
    }
    else if (ch == "+" || ch == "-") 
    {
        return 4;
    }
    else if (ch == "=" || ch == "<" || ch == ">") 
    {
        return 3;
    }
    else if (ch == "&" || ch == "&&") 
    {
        return 2;
    }
    else if (ch == "|" || ch == "||") 
    {
        return 1;
    }
    else 
    {
        return 0;
    }
}


// -------- OPERATOR CHECK --------
bool isOperator (string exp)
{
    return (exp == "*" || exp == "%" || exp == "/" || exp == "+" || exp == "-" ||
            exp == ">" || exp == "<" || exp == "=" || exp == "&" || exp == "&&" ||
            exp == "|" || exp == "||");
}

// -------- INSERT --------
ETNode* insertData (ETNode* current, string data)
{
    if (current == NULL)
    {
        ETNode* temp = new ETNode();
        temp->data = data;
        temp->left = NULL;
        temp->right = NULL;
        return temp;
    }

    if (isOperator(data) && isOperator(current->data))
    {
        if (precedence(data) <= precedence(current->data))
            {
                current->left = insertData(current->left, data);
            }
        else
            {
                current->right = insertData(current->right, data);
            }
    }
    else if (data < current->data)
    {
        current->left = insertData(current->left, data);
    }
    else
    {
        current->right = insertData(current->right, data);
    }

    return current;
}

// -------- SEARCH --------
ETNode* searchData (ETNode* current, string data)
{
    if (current == NULL)
    {
        cout << "Value Not Found in Tree.\n";
        return NULL;
    }

    if (current->data == data)
    {
        cout << "Value Found...\n";
        return current;
    }
    else if (current->data > data)
        {
            return searchData(current->left, data);
        }
    else
       {
         return searchData(current->right, data);
       }
}

// -------- DELETE --------
ETNode* deleteData (ETNode* current, string data)
{
    if (current == NULL)
    {
        cout << "Tree is Empty.\n";
        return NULL;
    }

    if (current->data == data)
    {
        if (current->left == NULL && current->right == NULL)
        {
            delete current;
            cout << "Deleted Successfully.\n";
            return NULL;
        }
        if (current->left == NULL)
        {
            ETNode* temp = current->right;
            delete current;
            cout << "Deleted Successfully.\n";
            return temp;
        }
        if (current->right == NULL)
        {
            ETNode* temp = current->left;
            delete current;
            cout << "Deleted Successfully.\n";
            return temp;
        }

        ETNode* temp = current->right;
        while (temp->left != NULL)
            temp = temp->left;

        current->data = temp->data;
        current->right = deleteData(current->right, temp->data);
    }
    else if (current->data > data)
    {
        current->left = deleteData(current->left, data);
    }
    else
    {
        current->right = deleteData(current->right, data);
    }

    return current;
}

// -------- TRAVERSALS --------
void preorder (ETNode* current)
{
    if (current != NULL)
    {
        cout << current->data << " ";
        preorder(current->left);
        preorder(current->right);
    }
}

void postOrder (ETNode* current)
{
    if (current != NULL)
    {
        postOrder(current->left);
        postOrder(current->right);
        cout << current->data << " ";
    }
}

void inorder (ETNode* current)
{
    if (current != NULL)
    {
        inorder(current->left);
        cout << current->data << " ";
        inorder(current->right);
    }
}

// -------- MAIN --------
int main ()
{
    int choice;
    string data;

      while (true)
    {
        cout << endl;
        cout <<  "1. Insert." << endl;
        cout <<  "2. Search." << endl;
        cout <<  "3. Delete.. " << endl;
        cout <<  "4  PreOrder." << endl;
        cout <<  "5. PostOrder." << endl;
        cout <<  "6. Inorder. " << endl;
        cout <<  "7. Exit." << endl << endl;
      
        cin >> choice;

        if (choice == 1)
        {
            cout << "Enter Data : ";
            cin >> data;
            root = insertData(root, data);
        }
        else if (choice == 2)
        {
            cout << "Enter Data : ";
            cin >> data;
            searchData(root, data);
        }
        else if (choice == 3)
        {
            cout << "Enter Data : ";
            cin >> data;
            root = deleteData(root, data);
        }
        else if (choice == 4)
        {
            preorder(root);
        }
        else if (choice == 5)
        {
            postOrder(root);
        }
        else if (choice == 6)
        {
            inorder(root);
        }
        else if (choice == 7)
        {
            cout << "Exit Successfully." << endl;
            break;
        }
        else
        {
            cout << "Invalid Choice!" << endl;
        }
    }

    return 0;
}
