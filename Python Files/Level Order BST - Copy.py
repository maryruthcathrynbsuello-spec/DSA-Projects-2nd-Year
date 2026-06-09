
class TreeNode:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None



class Tree:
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
            if p.data > data:
                p = p.left
            else:
                p = p.right

        if q.data > data:
            q.left = newNode
        else:
            q.right = newNode
    def height(self, root):
        if root is None:
            return 0
        lHeight = self.height(root.left)
        rHeight = self.height(root.right)
        return lHeight + 1 if lHeight > rHeight else rHeight + 1

    def printLevel(self, root, level):
        if root is None:
            return
        if level == 1:
            print(root.data, end=" ")
        elif level > 1:
            self.printLevel(root.left, level - 1)
            self.printLevel(root.right, level - 1)

    def display(self, root):
        h = self.height(root)
        for i in range(1, h + 1):
            self.printLevel(root, i)


def menu():
    print("1.Add")
    print("2.Display")
    print("3.Exit")
    choice = int(input("Enter Choice: "))
    return choice

def main():
    T = Tree()
    while True:
        choice = menu()
        if choice == 1:
            data = int(input("Enter data: "))
            T.add(data)
        elif choice == 2:
            T.display(T.root)
            print("\n")
        elif choice == 3:
            exit()
        else:
            print("Ivalid Choice")



main()

