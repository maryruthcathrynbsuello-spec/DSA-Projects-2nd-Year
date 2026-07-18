import random

#modify to print the numbers
def print_board(board):
    print("\n")
    for i, row in enumerate(board):
        formatted_row = [cell if cell in ['X', 'O'] else str(i * 3 + j + 1) for j, cell in enumerate(row)]
        print(" | ".join(formatted_row))
        print("-" * 9)
    print("\n")

#modify para ma check if mananalo kahit sinong player
def winCon(board, player):
    for i in range(3):
        if all([board[i][j] == player for j in range(3)]):
            return True
        if all([board[j][i] == player for j in range(3)]):
            return True
    if all([board[i][i] == player for i in range(3)]):
        return True
    if all([board[i][2 - i] == player for i in range(3)]):
        return True
    return False

#didnt modify
def is_full(board):
    return all(cell != ' ' for row in board for cell in row)

#decide if sino mauuna
def firstMove():
    choice = int(input("pick 0 for HEADS, pick 1 for TAILS: "))
    coin = random.randint(0,1)
    if choice == coin:
        print("You go first! you are 'X")
        return 'X'
    else:
        print("You go Second! you are 'O'")
        return 'O'

#checking if tapos na ang laban
def checkWinner(board, currentPlayer, bot):
    if winCon(board, currentPlayer):
        print_board(board)
        print(f"🎉 Player {currentPlayer} wins!")
        if bot == currentPlayer:
            print("The bot WINS!")
        else:
            print("You WIN!")
        return True
    elif is_full(board):
        print_board(board)
        print("It's a draw!")
        return True
    return False

#check if pwede mag palce sa cell
def checkCell(board, move):
    row, col = divmod(move, 3)
    if not (0 <= move <= 8):
        return 1
    if board[row][col] != ' ':
        return 2
    return 0


#check if mannaalo na yung bot
def botWin(board, currentPlayer):
    for i in range(3):
        for j in range(3):
            if board[i][j] == ' ':
                board[i][j] = currentPlayer
                if winCon(board, currentPlayer):
                    board[i][j] = ' '
                    return i, j
                board[i][j] = ' '
    return -1, -1

#check if mannalo ba yung player, para ma block
def botBlock(board, currentPlayer):
    opponent = 'O' if currentPlayer == 'X' else 'X'
    for i in range(3):
        for j in range(3):
            cell = board[i][j]
            if not cell in ['X', 'O']:
                board[i][j] = opponent
                if winCon(board, opponent):
                    board[i][j] = ' '
                    return i, j
                board[i][j] = ' '
    return -1, -1

#cehck if corner is occufied
def checkCorners(board, corners):
    occupied = []
    for i, j in corners:
        occupied.append((i, j, board[i][j]))

    return occupied

#check if all corners is occufied
def filledCorners(board, corners):
    corn = checkCorners(board, corners)
    for i, j, value in corn:
        if value == ' ':
            return False
    return True

#decide the next step for the strategy
def invalidNeighbor(corner):
    invalid = [-1, -1]
    cor1 = corner[0]
    cor2 = corner[1]

    if cor1 != invalid and cor2 != invalid:
        return 'BOTH'
    if cor1 != invalid or cor2 != invalid:
        return 'ONE'
    else:
        return 'NONE'

#check the adjacent corners if empty sila
def cornerNeighbors(board, corners, index):
    current = board[(corners[index])[0]][(corners[index])[1]]
    prev = board[(corners[(index - 1) % 4])[0]][(corners[(index - 1) % 4])[1]]
    next = board[(corners[(index + 1) % 4])[0]][(corners[(index + 1) % 4])[1]]

    if  prev == next == current:
        return [-1,-1], [-1,-1]
    elif prev == current and next == ' ':
        return [-1,-1], corners[(index + 1) % 4]
    elif prev == ' ' and next == current:
        return corners[(index - 1) % 4], [-1,-1]
    else:
        return corners[(index - 1) % 4], corners[(index + 1) % 4]

#cehcking the edge deighbors if theyre empty, and decide what to move next
def edgeNeighbors(board, edge, corner, index):
    current = board[(edge[index])[0]][(edge[index])[1]]
    opponent = 'X' if current == 'X' else 'O'
    prev = board[(edge[(index - 1) % 4])[0]][(edge[(index - 1) % 4])[1]]
    next = board[(edge[(index)])[0]][(edge[(index)])[1]]


    if prev == next == ' ':
        choice = random.choice([corner[(index - 1) % 4], corner[(index - 1) % 4]])
        return "SAFE", choice
    elif prev == opponent and next == ' ':

        return "NEXT", corner[(index + 1) % 4]
    elif next == opponent and prev == ' ':
        return "PREV", corner[(index - 1) % 4]
    else:
        return "BLOCKED", None

#if no moves are available that can benefit the bot, choose random empty cell
def emptyMoves(board, move):
    available = [ (i, j) for (i, j) in move if board[i][j] == ' ' ]
    if available:
        return random.choice(available)
    return None


# bot brain
def botMove(board, currentPlayer, moveCount):
    print("Bot moves")

    #place when the bot is wiining
    block = botWin(board, currentPlayer)
    if block[0] != -1:
        return block

    #block the player from winning
    block = botBlock(board, currentPlayer)
    if block[0] != -1:
        return block

    #coordinqates for priotize
    cornerCells = [(0, 0), (0, 2), (2, 2),  (2, 0)]
    edgeCells = [(0,1),(1,2), (2,1),(1,0),]

    #if the bot moves first, it will do a strategy to win
    if moveCount == 0:
        move = cornerCells[random.randint(0, 3)]
        return move[0], move[1]
    #if the bot moves first it will try its best to win, by priotitizing corners next edges
    elif moveCount == 1:
        if board[1][1] == 'X':
            availableCorners = [(i, j) for i, j in cornerCells if board[i][j] == ' ']
            if availableCorners:
                return random.choice(availableCorners)
            else:
                available_edges = [(i, j) for i, j in edgeCells if board[i][j] == ' ']
                return random.choice(available_edges)
        else:
            if board[1][1] == ' ':
                return 1, 1
            else:
                available_moves = [(i, j) for i, j in cornerCells + edgeCells if board[i][j] == ' ']
                return random.choice(available_moves)

    #if the bot has no chance of winning, it will try to make it a draw
    elif board[1][1] == 'O' and moveCount >= 3:
        move = emptyMoves(board, cornerCells)
        if filledCorners(board, cornerCells):
            move = emptyMoves(board, edgeCells)
        return move[0], move[1]

    else:
        #checking to see if the corners are all filled, then that means that there only dew slots available
        if filledCorners(board, cornerCells):
            move = random.choice(edgeCells)
            return move[0], move[1]

        # if the bots move first and the player doesnt pick the middle as its first move the bot is going to win
        else:
            #ceheck every corner to run the startegy
            for index, corner in enumerate(cornerCells):
                row, col = corner

                #if it is a corner character, then it will try to implement the strategy
                if board[row][col] == currentPlayer:
                    corner = cornerNeighbors(board, cornerCells, index)
                    cornResult = invalidNeighbor(corner)

                    #if both its adjacent corner is character, and the edge neighbors are empty then the bot will win
                    if cornResult == 'BOTH':
                        edge, move = edgeNeighbors(board, edgeCells, cornerCells, index)
                        row, col = move[0], move[1]
                        return row, col

                    #if only one of the adjacnet corner is charcter, then it will move on to the next character to implement strategy
                    elif cornResult == 'ONE':
                        edge, move = edgeNeighbors(board, edgeCells, cornerCells, index)
                        if edge == 'BLOCKED':
                            continue
                        else:
                            row, col = move[0], move[1]
                            return row, col

                    #if the player prioritize corner then its impossible for the strategy to be implemented, the bot blocks the palyer from winning
                    elif cornResult == 'NONE':
                        choice = edgeNeighbors(board, edgeCells, index)
                        while True:
                            row, col = random.choice(choice)
                            if board[row][col] == ' ':
                                return row, col


#main function
def play_game():
    board = [[' ' for _ in range(3)] for _ in range(3)]
    moveCount = 0

    player = firstMove()
    currentPlayer = 'X'
    bot = 'O' if player == 'X' else 'X'
    if player == 'O':
        botRow, botCol = botMove(board, currentPlayer, moveCount)
        board[botRow][botCol] = currentPlayer
        currentPlayer = 'O' if currentPlayer == 'X' else 'X'
        moveCount += 1

    while True:

        try:
            if player == currentPlayer:
                print_board(board)
                move = int(input(f"Player {player}, choose a position (1-9): ")) - 1
                cell = checkCell(board, move)

                if cell == 1:
                    print("Position must be between 1 and 9.")
                    continue
                elif cell == 2:
                    print("Cell already taken. Try again.")
                    continue

                row, col = divmod(move, 3)

            else:
                row, col = botMove(board, currentPlayer, moveCount)
        except ValueError:
            print("Please enter a valid number.")
            continue


        board[row][col] = currentPlayer
        moveCount += 1

        if checkWinner(board, currentPlayer, bot):
            break
        currentPlayer = 'O' if currentPlayer == 'X' else 'X'

play_game()