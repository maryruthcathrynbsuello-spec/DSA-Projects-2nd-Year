class TreeNode:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None

class BSTree:
    def __init__(self):
        self.root = None

    def add(self):
        self.root = TreeNode('*')
        self.root.left = TreeNode('+')
        self.root.right = TreeNode('-')
        self.root.left.left = TreeNode('5')
        self.root.left.right = TreeNode('7')
        self.root.right.left = TreeNode('9')
        self.root.right.right = TreeNode('10')


    def InDisplay(self, TreeNode):
        if TreeNode is None:
            return
        self.InDisplay(TreeNode.left)
        print(TreeNode.data, end=" ")
        self.InDisplay(TreeNode.right)

    def preOrder(self, TreeNode):
        if TreeNode is None:
            return
        print(TreeNode.data, end=" ")
        self.preOrder(TreeNode.left)
        self.preOrder(TreeNode.right)

    def postOrder(self, TreeNode):
        if TreeNode is None:
            return
        self.postOrder(TreeNode.left)
        self.postOrder(TreeNode.right)
        print(TreeNode.data, end=" ")



def menu():
    print("1. InOrder")
    print("2. PreOrder")
    print("3. PostOrder")
    print("4. Exit")
    choice = int(input("Enter your choice: "))
    return choice

def main():
    t = BSTree()
    t.add()

    while True:
        choice = menu()
        if choice == 1:
            t.InDisplay(t.root)
            print()
        elif choice == 2:
            t.preOrder(t.root)
        elif choice == 3:
            t.postOrder(t.root)
        elif choice == 4:
            exit()
        else:
            print("Invalid Input")


main()





