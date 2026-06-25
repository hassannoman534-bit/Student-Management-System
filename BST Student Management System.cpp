#include <iostream>
using namespace std;
class Node
{
public:
    int id;
    string name;
    float cgpa;
    Node *left;
    Node *right;
    Node(int i, string n, float gpa)
    {
        id = i;
        name = n;
        cgpa = gpa;
        left = right = NULL;
    }
};
class StudentTree
{
    Node *root;

public:
    StudentTree()
    {
        root = NULL;
    }

    void insertStudent(int i, string n, float c)
    {
        Node *newNode = new Node(i, n, c);
        if (root == NULL)
        {
            root = newNode;
            cout << "Student id = " << i << " Name = " << n << " Cgpa = " << c << " inserted\n";
            return;
        }
        Node *temp = root;
        while (true)
        {
            if (i < newNode->id)
            {
                if (temp->left == NULL)
                {
                    temp->left = newNode;
                    cout << "Student id = " << i << " Name = " << n << " Cgpa = " << c << " inserted\n";
                    return;
                }
                temp = temp->left;
            }
            else
            {
                if (temp->right == NULL)
                {
                    temp->right = newNode;
                    cout << "Student id = " << i << " Name = " << n << " Cgpa = " << c << " inserted\n";
                    return;
                }
                temp = temp->right;
            }
        }
    }

    void inorder(Node *root)
    {
        if (root)
        {
            inorder(root->left);
            cout << root->id << " - " << root->name << " - " << root->cgpa << endl;
            inorder(root->right);
        }
        else
        {
            cout << "Empty\n";
        }
    }
    void displayIN()
    {
        cout << "\n Students Data \n";
        inorder(root);
    }

    void Preorder(Node *root)
    {
        if (root)
        {
            cout << root->id << " - " << root->name << " - " << root->cgpa << endl;
            Preorder(root->left);
            Preorder(root->right);
        }
        else
        {
            cout << "Empty\n";
        }
    }

    void displayPre()
    {
        Preorder(root);
    }

    void Postorder(Node *root)
    {
        if (root)
        {
            Postorder(root->left);
            Postorder(root->right);
            cout << root->id << " - " << root->name << " - " << root->cgpa << endl;
        }
        else
        {
            cout << "Empty\n";
        }
    }

    void displayPost()
    {
        Postorder(root);
    }

    void SS(int i)
    {
        cout << "\nSearching student Result\n";
        searchStudent(root, i);
    }
    void searchStudent(Node *root, int i)
    {
        if (root == NULL)
        {
            cout << "Student not found\n";
            return;
        }
        Node *temp = root;
        if (i == temp->id)
        {
            cout << "Student found\n";
            return;
        }
        if (i < temp->id)
        {
            searchStudent(temp->left, i);
        }
        if (i > temp->id)
        {
            searchStudent(temp->right, i);
        }
    }
    void CGPA(int i, float cgpa)
    {
        updateCGPA(root, i, cgpa);
    }
    void updateCGPA(Node *root, int i, float cgpa)
    {
        if (root == NULL)
        {
            cout << "Student not found\n";
            return;
        }
        Node *temp = root;
        if (i == temp->id)
        {
            temp->cgpa = cgpa;
            cout << "Student id = " << temp->id << " cgpa updated to = " << temp->cgpa << endl;
            return;
        }
        if (i < temp->id)
        {
            updateCGPA(temp->left, i, cgpa);
        }
        if (i > temp->id)
        {
            updateCGPA(temp->right, i, cgpa);
        }
    }
    Node *deleteStudent(Node *root, int i)
    {
        if (root == NULL)
        {
            cout << "No student to delete\n";
            return root;
        }
        if (i < root->id)
        {
            root->left = deleteStudent(root->left, i);
        }
        else if (i > root->id)
        {
            root->right = deleteStudent(root->right, i);
        }
        else
        {
            if (root->left == NULL and root->right == NULL)
            {
                delete root;
                return NULL;
            }
            if (root->right == NULL)
            {
                Node *temp = root->left;
                delete root;
                return temp;
            }
            else if (root->left == NULL)
            {
                Node *temp = root->right;
                delete root;
                return temp;
            }
            else
            {
                Node *temp = findMin(root->right);
                root->cgpa = temp->cgpa;
                root->id = temp->id;
                root->name = temp->name;
                root->right = deleteStudent(root->right, temp->id);
            }
        }
        return root;
    }
    Node *findMin(Node *root)
    {
        if (root == NULL)
            return root;
        Node *temp = root;
        while (temp->left != NULL)
        {
            temp = temp->left;
        }
        return temp;
    }

    void delSTUDENT(int i)
    {
        deleteStudent(root, i);
    }
};
int main()
{
    StudentTree st;
    int choice;
    do
    {
        cout << "~-----Student Management-----~\n";
        cout << "1) - Insert Student\n";
        cout << "2) - Update CGPA\n";
        cout << "3) - Display Preorder\n";
        cout << "4) - Display Inorder\n";
        cout << "5) - Display Postorder\n";
        cout << "6) - Delete Student\n";
        cout << "7) - Search Student\n";
        cout << "8) - EXIT\n";
        cout << "Enter your choice : ";
        cin >> choice;
        switch (choice)
        {
        case 1:
        {
            int i;
            string n;
            float cgpa;
            cin.ignore();
            cout << "Enter name of student : ";
            getline(cin, n);
            cout << "Enter id of student : ";
            cin >> i;
            cout << "Enter cgpa : ";
            cin >> cgpa;
            st.insertStudent(i, n, cgpa);
            break;
        }

        case 2:
        {
            float cg;
            int id;

            cout << "Enter id to change : ";
            cin >> id;

            cout << "Enter new cgpa : ";
            cin >> cg;

            st.CGPA(id, cg);
            break;
        }

        case 3:
        {
            st.displayPre();
            break;
        }

        case 4:
        {
            st.displayIN();
            break;
        }

        case 5:
        {
            st.displayPost();
            break;
        }

        case 6:
        {
            int i;
            cout << "Enter id to delete student : ";
            cin >> i;
            st.delSTUDENT(i);
            break;
        }

        case 7:
        {
            int i;

            cout << "Enter id to search student : ";
            cin >> i;

            st.SS(i);
            break;
        }
        default:
            break;
        }

    } while (choice != 8);
}
