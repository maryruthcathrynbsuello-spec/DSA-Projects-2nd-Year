# ----------- Node Classes -----------
class Node:
    def __init__(self, data):
        self.data = data
        self.next = None

class TreeNode:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None

# ----------- Linked List -----------
class LinkedList:
    def __init__(self):
        self.head = None

    def insert(self, x):
        new_node = Node(x)
        if not self.head:
            self.head = new_node
        else:
            current = self.head
            while current.next:
                current = current.next
            current.next = new_node

    def delete(self, x):
        current = self.head
        prev = None

        while current:
            if current.data == x:
                if prev:
                    prev.next = current.next
                else:
                    self.head = current.next
                print(f"Deleted: {x}")
                return
            prev = current
            current = current.next

        print("Value not found")

    def display(self):
        current = self.head
        print("Linked List:", end=" ")
        while current:
            print(current.data, end=" -> ")
            current = current.next
        print("None")

    def save(self, filename="numbers.txt"):
        with open(filename, "w") as f:
            current = self.head
            while current:
                f.write(str(current.data) + "\n")
                current = current.next

    def load(self, filename="numbers.txt"):
        self.head = None
        try:
            with open(filename, "r") as f:
                for line in f:
                    self.insert(int(line.strip()))
        except FileNotFoundError:
            ("Not found making file")


# ----------- BST -----------
class BST:
    def __init__(self):
        self.root = None

    def insert(self, x):
        if self.root is None:
            self.root = TreeNode(x)
            return

        current = self.root
        while True:
            if x < current.data:
                if current.left is None:
                    current.left = TreeNode(x)
                    return
                current = current.left
            else:
                if current.right is None:
                    current.right = TreeNode(x)
                    return
                current = current.right

    def build_from_list(self, ll):
        self.root = None
        current = ll.head
        while current:
            self.insert(current.data)
            current = current.next

    def search(self, x):
        current = self.root
        while current:
            if current.data == x:
                return True
            current = current.left if x < current.data else current.right
        return False

    def preorder(self, node):
        if node:
            print(node.data, end=" ")
            self.preorder(node.left)
            self.preorder(node.right)

    def inorder(self, node):
        if node:
            self.inorder(node.left)
            print(node.data, end=" ")
            self.inorder(node.right)

    def postorder(self, node):
        if node:
            self.postorder(node.left)
            self.postorder(node.right)
            print(node.data, end=" ")


# ----------- Menu -----------
def menu():
    ll = LinkedList()
    bst = BST()

    ll.load()
    bst.build_from_list(ll)

    while True:
        print("\n--- MENU ---")
        print("1. Add value")
        print("2. Delete value")
        print("3. Display Linked List")
        print("4. Search in BST")
        print("5. Display BST Traversals")
        print("6. Exit")

        choice = input("Enter choice: ")

        if choice == "1":
            x = int(input("Enter value: "))
            ll.insert(x)

        elif choice == "2":
            x = int(input("Enter value: "))
            ll.delete(x)

        elif choice == "3":
            ll.display()

        elif choice == "4":
            x = int(input("Search value: "))
            print("Found" if bst.search(x) else "Not Found")

        elif choice == "5":
            print("Preorder:", end=" ")
            bst.preorder(bst.root)
            print("\nInorder:", end=" ")
            bst.inorder(bst.root)
            print("\nPostorder:", end=" ")
            bst.postorder(bst.root)
            print()

        elif choice == "6":
            ll.save()
            print("Exit")
            break

        else:
            print("Invalid choice")
            continue

        ll.save()
        bst.build_from_list(ll)

menu()
