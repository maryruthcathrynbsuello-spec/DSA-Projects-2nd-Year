def print_board(board):
    print("\n")
    pos = 1
    for i in range(3):
        for j in range(3):
            cell = board[i][j]
            if cell == ' ':
                print(pos, end='')
            else:
                print(cell, end='')
            if j < 2:
                print(" | ", end='')
            pos += 1
        print()
        if i < 2:
            print("-" * 5)
    print("\n")

def check_winner(board, player):
    for i in range(3):
        if board[i][0] == player and board[i][1] == player and board[i][2] == player:
            return True
        if board[0][i] == player and board[1][i] == player and board[2][i] == player:
            return True
    if board[0][0] == player and board[1][1] == player and board[2][2] == player:
        return True
    if board[0][2] == player and board[1][1] == player and board[2][0] == player:
        return True
    return False

def is_full(board):
    for i in range(3):
        for j in range(3):
            if board[i][j] == ' ':
                return False
    return True

def bot_move(board):
    # Try to win
    for i in range(3):
        for j in range(3):
            if board[i][j] == ' ':
                board[i][j] = 'O'
                if check_winner(board, 'O'):
                    return
                board[i][j] = ' '

    # Try to block player
    for i in range(3):
        for j in range(3):
            if board[i][j] == ' ':
                board[i][j] = 'X'
                if check_winner(board, 'X'):
                    board[i][j] = 'O'
                    return
                board[i][j] = ' '

    # Take center
    if board[1][1] == ' ':
        board[1][1] = 'O'
        return

    # Take corners
    corners = [(0, 0), (0, 2), (2, 0), (2, 2)]
    for k in range(4):
        r = corners[k][0]
        c = corners[k][1]
        if board[r][c] == ' ':
            board[r][c] = 'O'
            return

    # Take sides
    sides = [(0, 1), (1, 0), (1, 2), (2, 1)]
    for k in range(4):
        r = sides[k][0]
        c = sides[k][1]
        if board[r][c] == ' ':
            board[r][c] = 'O'
            return

def play_game():
    board = [[' ', ' ', ' '],
             [' ', ' ', ' '],
             [' ', ' ', ' ']]
    current_player = 'X'

    while True:
        print_board(board)

        if current_player == 'X':
            try:
                move = int(input("Choose a position (1-9): "))
            except:
                print("Invalid input.")
                continue

            if move < 1 or move > 9:
                print("Please choose a number from 1 to 9.")
                continue

            row = (move - 1) // 3
            col = (move - 1) % 3

            if board[row][col] != ' ':
                print("Cell already taken.")
                continue

            board[row][col] = 'X'
        else:
            print("bot is making a move...")
            bot_move(board)

        if check_winner(board, current_player):
            print_board(board)
            if current_player == 'X':
                print("You win!")
            else:
                print("bot wins!")
            break
        elif is_full(board):
            print_board(board)
            print("It's a draw!")
            break

        current_player = 'O' if current_player == 'X' else 'X'

play_game()