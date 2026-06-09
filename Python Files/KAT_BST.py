class Node:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None

class Tree:
    def __init__(self):
        self.root = None
        self.filename = "KatBST.txt"

    def add(self, data):
        newNode = Node(data)
        if self.root is None:
            self.root = newNode
            return False

        current = self.root
        while True:
            if data < current.data:
                if current.left is None:
                    current.left = Node(data)
                    return True
                current = current.left

            elif data > current.data:
                if current.right is None:
                    current.right = Node(data)
                    return True
                current = current.right

            else:
                return False

    def search(self, node, key):
        if node is None:
            return False
        if node.data == key:
            return True
        elif key < node.data:
            node.right = self.search(node.left, key)
        else:
            return self.search(node.right, key)

    def delete(self, node, key):
        if not node:
            return None
        if key < node.data:
            node.left = self.delete(node.left, key)
        elif key > node.data:
            node.right = self.delete(node.right, key)
        else:
            if not node.left:
                return node.right
            if not node.right:
                return node.left

            successor = self.minNode(node.right)
            node.data = successor.data
            node.right = self.delete(node.right, successor.data)
        return node

    def minNode(self, node):
        current = node
        while current.left:
            current = current.left
        return current

    def height(self, node):
        if not node:
            return 0
        left_height = self.height(node.left)
        right_height = self.height(node.right)
        return max(left_height, right_height) + 1

    def savelevel(self, node, level, file):
        if not node:
            return
        if level == 1:
            file.write(str(node.data) + ",")
        else:
            self.savelevel(node.left, level - 1, file)
            self.savelevel(node.right, level - 1, file)

    def save(self):
        if not self.root:
            return
        with open(self.filename, "w") as file:
            h = self.height(self.root)
            for level in range(1, h +1):
                self.savelevel(self.root, level, file)

    def load(self, data):
        try:
            self.root = None
            with open(self.filename, "r") as file:
                data = file.read().strip().split(",")
                for num in data:
                    if num.strip():
                        try:
                            self.add(int(num))
                        except ValueError:
                            print("Invalid")
        except FileNotFoundError:
            print("Not Found")

    def preorder(self, node):
        if node:
            print(node.data, end=" ")
            self.preorder(node.left)
            self.preoder(node.right)

    def inoder(self, node):
        if node:
            self.inoder(node.left)
            print(node.data, end=" ")
            self.inoder(node.right)

    def postorder(self, node):
        if node:
            self.postorder(node.left)
            self.postorder(node.right)
            print(node.data, end=" ")

def menu():
    t = Tree()
    t.load()

    while True:
        print("~~~~~/ MENU /~~~~~")
        print("1. Add Value")
        print("2. Delete Value")
        print("3. Display Values")
        print("4. Search Value")
        print("5. Exit")
        choice = input("Choice: ")

        if choice  == "1":
            try:
                value = int(input("Enter value: "))
                t.add(value)
            except ValueError:
                print("Invalid")
        elif choice == "2":
            try:
                value = int(input("Enter value: "))
            if