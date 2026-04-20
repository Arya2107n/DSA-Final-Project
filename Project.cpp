#include <iostream>
#include <string>
using namespace std;

// ---------------- STUDENT BST ---------------- //

struct Student {
    int id;
    string name;
    Student* left;
    Student* right;

    Student(int i, string n) {
        id = i;
        name = n;
        left = right = NULL;
    }
};

Student* insertStudent(Student* root, int id, string name) {
    if (root == NULL)
        return new Student(id, name);

    if (id < root->id)
        root->left = insertStudent(root->left, id, name);
    else
        root->right = insertStudent(root->right, id, name);

    return root;
}

void showStudents(Student* root) {
    if (root == NULL)
        return;

    showStudents(root->left);
    cout << root->id << " " << root->name << endl;
    showStudents(root->right);
}

int diff(int a, int b) {
    return (a > b) ? (a - b) : (b - a);
}

Student* closest(Student* root, int id) {
    if (root == NULL) return NULL;

    Student* res = root;

    while (root != NULL) {
        if (diff(root->id, id) < diff(res->id, id)) {
            res = root;
        }

        if (id < root->id)
            root = root->left;
        else
            root = root->right;
    }

    return res;
}

Student* minNode(Student* root) {
    while (root && root->left) {
        root = root->left;
    }
    return root;
}

Student* deleteStudent(Student* root, int id) {
    if (root == NULL)
        return NULL;

    if (id < root->id) {
        root->left = deleteStudent(root->left, id);
    }
    else if (id > root->id) {
        root->right = deleteStudent(root->right, id);
    }
    else {
        if (root->left == NULL) {
            Student* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            Student* temp = root->left;
            delete root;
            return temp;
        }
        Student* temp = minNode(root->right);
        root->id = temp->id;
        root->name = temp->name;
        root->right = deleteStudent(root->right, temp->id);
    }
    return root;
}
// ---------------- BOOK BST ---------------- //
struct Book {
    int id;
    string name;
    int qty;
    Book* left;
    Book* right;

    Book(int i, string n, int q) {
        id = i;
        name = n;
        qty = q;
        left = right = NULL;
    }
};

Book* insertBook(Book* root, int id, string name, int qty) {
    if (root == NULL)
        return new Book(id, name, qty);

    if (id < root->id)
        root->left = insertBook(root->left, id, name, qty);
    else
        root->right = insertBook(root->right, id, name, qty);

    return root;
}

void inorder(Book* root) {
    if (!root) return;

    inorder(root->left);
    cout << root->id << " " << root->name << " (" << root->qty << ")\n";
    inorder(root->right);
}

void preorder(Book* root) {
    if (!root) return;

    cout << root->id << " " << root->name << " (" << root->qty << ")\n";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Book* root) {
    if (!root) return;

    postorder(root->left);
    postorder(root->right);
    cout << root->id << " " << root->name << " (" << root->qty << ")\n";
}

void buyBook(Book* root, int id) {
    if (!root) return;

    if (id < root->id)
        buyBook(root->left, id);
    else if (id > root->id)
        buyBook(root->right, id);
    else {
        if (root->qty > 0) {
            root->qty--;
            cout << "Book purchased: " << root->name << endl;
        } else {
            cout << "Out of stock\n";
        }
    }
}

// ---------------- MAIN ---------------- //

int main() {
    Student* studentRoot = NULL;
    Book* bookRoot = NULL;

    int ch;

    do {
        cout << "\n1 Add Student\n2 Show Students\n3 Delete Student\n4 Closest Student\n";
        cout << "5 Add Book\n6 Show Books (Inorder)\n7 Preorder\n8 Inorder\n9 Postorder\n10 Buy Book\n0 Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        if (ch == 1) {
            int id;
            string name;
            cout << "Enter id name: ";
            cin >> id >> name;
            studentRoot = insertStudent(studentRoot, id, name);
        }

        else if (ch == 2) {
            showStudents(studentRoot);
        }

        else if (ch == 3) {
            int id;
            cout << "Enter id: ";
            cin >> id;
            studentRoot = deleteStudent(studentRoot, id);
        }

        else if (ch == 4) {
            int id;
            cout << "Enter id: ";
            cin >> id;

            Student* s = closest(studentRoot, id);
            if (s)
                cout << "Closest Student: " << s->id << " " << s->name << endl;
            else
                cout << "No students found\n";
        }

        else if (ch == 5) {
            int id, qty;
            string name;
            cout << "Enter id name qty: ";
            cin >> id >> name >> qty;
            bookRoot = insertBook(bookRoot, id, name, qty);
        }

        else if (ch == 6) {
            cout << "Books (Inorder):\n";
            inorder(bookRoot);
        }

        else if (ch == 7) {
            preorder(bookRoot);
        }

        else if (ch == 8) {
            inorder(bookRoot);
        }

        else if (ch == 9) {
            postorder(bookRoot);
        }

        else if (ch == 10) {
            int id;
            cout << "Enter book id: ";
            cin >> id;
            buyBook(bookRoot, id);
        }

    } while (ch != 0);

    return 0;
}