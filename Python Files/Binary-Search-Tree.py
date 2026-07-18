class Node:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None


class Tree:
    def __init__(self):
        self.root = None

    def add(self, data):
        newNode = Node(data)
        q = p = self.root

        if p is None:
            self.root = newNode
            return

        while p is not None:
            q = p
            if p.data > data:
                p = p.left
            else:
                p = p.right

        if q.data > data:
            q.left = newNode
        else:
            q.right = newNode

    def delete(self, data):
        self.root = self.delNode(self.root, data)

    def delNode(self, root, key):
        if root is None:
            return None
        if root.data > key:
            root.left = self.delNode(root.left, key)
        elif root.data < key:
            root.right = self.delNode(root.right, key)
        else:
            if root.left is None:
                return root.right
            elif root.right is None:
                return root.left

            cur = root.right
            while cur.left is not None:
                cur = cur.left
            root.data = cur.data
            root.right = self.delNode(root.right, cur.data)
        return root

    def inOrder(self, node):
        if node is None:
            return
        self.inOrder(node.left)
        print(node.data)
        self.inOrder(node.right)

    def display(self):
        print("InOrder: ")
        self.inOrder(self.root)

def menu():
    print("Menu")
    print("1. Add")
    print("2. Delete")
    print("3. Display")
    print("4. Exit")
    return input("Enter Choice:")

def main():
    t = Tree()
    while True:
        match menu():
            case "1":
                t.add(input("Enter data"))
                print("Successfully inserted")
            case "2":
                name = input("Enter name: ")
                t.delete(name)
            case "3":
                t.display()
            case "4":
                exit(0)

if __name__ == '__main__':
    main()