class IterativeDes:
    def __init__(self, input_arr):
        self.arr = input_arr
        self.size = len(input_arr)

    # PARA SA DESCENDING TOH (ITERATIVE)
    def is_descending(self):
        for i in range(self.size - 1):
            if self.arr[i] < self.arr[i + 1]:
                return False
        return True

    # PARA SA OCCURENCE (RECURSIVE)
    def occurrences(self, target, index=0):
        if index >= self.size:
            return 0
        if self.arr[index] == target:
            return 1 + self.occurrences(target, index + 1)
        else:
            return self.occurrences(target, index + 1)

    # PARA SA FIND THE SMALLEST (ITERATIVE)
    def find_small(self):
        value = self.arr[0]
        for i in range(self.size):
            if self.arr[i] < value:
                value = self.arr[i]
        return value

    # PARA SA FIND THE SMALLEST (RECURSIVE)
    def hanap_small(self, index=0):
        if index == self.size - 1:
            return self.arr[index]
        smallest_of_all = self.hanap_small(index + 1)
        if self.arr[index] < smallest_of_all:
            return self.arr[index]
        else:
            return smallest_of_all

    # PARA SA PALINDROME (ITERATIVE)
    def is_palindrome(self):
        left = 0
        right = self.size - 1
        while left < right:
            if self.arr[left] != self.arr[right]:
                return False
            left += 1
            right -= 1
        return True

    # PARA SA PALINDROME (RECURSIVE)
    def is_palindrome2(self, left=0, right=None):
        if right is None:
            right = self.size - 1
        if left >= right:
            return True
        if self.arr[left] != self.arr[right]:
            return False
        return self.is_palindrome2(left + 1, right - 1)


if __name__ == "__main__":
    ang_array = [1, 2, 3, 2, 1]
    checker = IterativeDes(ang_array)

    # DESCENDING
    if checker.is_descending():
        print("The Array is in Descending Order")
    else:
        print("The Array is not in Descending Order")

    # OCCURENCE
    find = 2
    count = checker.occurrences(find)
    print(f"The number {find} shows up {count} times in the array.")

    # FIND THE SMALLEST (ITERATIVE)
    smallest = checker.find_small()
    print(f"The Smallest number is {smallest}")

    # FIND THE SMALLEST (RECURSIVE)
    smallest2 = checker.hanap_small()
    print(f"The Smallest number is {smallest2}")

    # PALINDROME ARRAY (ITERATIVE)
    if checker.is_palindrome():
        print("The array is a PALINDROME")
    else:
        print("The Array is NOT a PALINDROME")

    # PALINDROME ARRAY (RECURSIVE)
    if checker.is_palindrome2():
        print("The array is a PALINDROME")
    else:
        print("The Array is NOT a PALINDROME")