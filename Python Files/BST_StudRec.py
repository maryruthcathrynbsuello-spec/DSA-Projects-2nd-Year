class TreeNode:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None


class BSTree:
    def __init__(self):
        self.root = None

    def add(self, data):
        newNode = TreeNode(data)
        p = q = self.root

        if p is None:
            self.root = newNode
            return

        while p is not None:
            q = p
            if data < p.data:
                p = p.left
            else:
                p = p.right

        if data < q.data:
            q.left = newNode
        else:
            q.right = newNode

    def inOrder(self, node):
        if node is None:
            return
        self.inOrder(node.left)
        print(node.data, end=" ")
        self.inOrder(node.right)

    def display(self):
        self.inOrder(self.root)
        print()


def menu():
    print("1. Add")
    print("2. Display")
    print("3. Exit")
    return int(input("Select Choice [1-3]: "))


def main():
    B = BSTree()

    while True:
        choice = menu()
        if choice == 1:
            data = int(input("Enter data: "))
            B.add(data)

        elif choice == 2:
            B.display()

        elif choice == 3:
            break

        else:
            print("Invalid Choice")


main()