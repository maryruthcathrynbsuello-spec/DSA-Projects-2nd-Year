class Node:
    def __init__(self, data):
        self.data = data
        self.right = None
        self.left = None

class BinaryTree:
    def __init__(self):
        self.root = None

    def build(self):
        self.root = Node("+")
        self.root.left = Node("/")
        self.root.right = Node("*")
        self.root.left.left = Node("8")
        self.root.left.right = Node("4")
        self.root.right.left = Node("6")
        self.root.right.right = Node("3")
        return self.root


    #LNR
    def infix(self, n):
        if n is None:
            return
        self.infix(n.left)
        print(n.data, end = " ")
        self.infix(n.right)
    #LRN
    def postfix(self, n):
        if n is None:
            return
        self.postfix(n.left)
        self.postfix(n.right)
        print(n.data, end = " ")
    #NLR
    def prefix(self, n):
        if n is None:
            return
        print(n.data, end = " ")
        self.prefix(n.left)
        self.prefix(n.right)


    def evaluate(self, n):
        if n is None:
            return 0
        if n.left is None and n.right is None:
            return int(n.data)

        if n.data == "*":
            return self.evaluate(n.left) * self.evaluate(n.right)
        elif n.data == "+":
            return self.evaluate(n.left) + self.evaluate(n.right)
        elif n.data == "-":
            return self.evaluate(n.left) - self.evaluate(n.right)
        elif n.data == "/":
            return self.evaluate(n.left) / self.evaluate(n.right)
        return 0

def insert_bst(root, value):
    if root is None:
         return Node(value)
    if value < root.data:
        root.left = insert_bst(root.left, value)
    else:
        root.right = insert_bst(root.right, value)

    return root

def main():
    bt = BinaryTree()
    r = bt.build()
    print("\nInfix Traversal: ", end="")
    bt.infix(r)
    print("\nPostfix Traversal: ", end="")
    bt.postfix(r)
    print("\nPrefix Traversal: ", end="")
    bt.prefix(r)
    print("\nEvaluation: ", bt.evaluate(r))

main()
