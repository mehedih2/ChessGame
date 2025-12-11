#include <SFML/Graphics.hpp>
#include "Piece.hpp"
#include <vector>
#include <memory>
#include <iostream>

const int squareSize = 100;

bool isMoveLegal(Piece *piece, int destRow, int destCol, const std::vector<std::unique_ptr<Piece>> &pieces)
{
    for (auto &p : pieces)
        if (p->row == destRow && p->col == destCol && p->color == piece->color)
            return false;

    int dr = destRow - piece->row;
    int dc = destCol - piece->col;

    switch (piece->type)
    {
    case PieceType::Pawn:
    {
        int direction = (piece->color == PieceColor::White) ? -1 : 1;
        if (dc == 0 && dr == direction)
        {
            for (auto &p : pieces)
                if (p->row == destRow && p->col == destCol)
                    return false;
            return true;
        }
        if (dc == 0 && dr == 2 * direction &&
            ((piece->color == PieceColor::White && piece->row == 6) ||
             (piece->color == PieceColor::Black && piece->row == 1)))
        {
            for (auto &p : pieces)
                if ((p->row == piece->row + direction && p->col == destCol) || (p->row == destRow && p->col == destCol))
                    return false;
            return true;
        }
        if ((dc == 1 || dc == -1) && dr == direction)
        {
            for (auto &p : pieces)
                if (p->row == destRow && p->col == destCol && p->color != piece->color)
                    return true;
        }
        return false;
    }

    case PieceType::Rook:
    {
        if (dr != 0 && dc != 0)
            return false;
        int stepRow = (dr == 0) ? 0 : (dr / abs(dr));
        int stepCol = (dc == 0) ? 0 : (dc / abs(dc));
        int r = piece->row + stepRow;
        int c = piece->col + stepCol;
        while (r != destRow || c != destCol)
        {
            for (auto &p : pieces)
                if (p->row == r && p->col == c)
                    return false;
            r += stepRow;
            c += stepCol;
        }
        return true;
    }

    case PieceType::Bishop:
    {
        if (abs(dr) != abs(dc))
            return false;
        int stepRow = (dr > 0) ? 1 : -1;
        int stepCol = (dc > 0) ? 1 : -1;
        int r = piece->row + stepRow;
        int c = piece->col + stepCol;
        while (r != destRow && c != destCol)
        {
            for (auto &p : pieces)
                if (p->row == r && p->col == c)
                    return false;
            r += stepRow;
            c += stepCol;
        }
        return true;
    }

    case PieceType::Queen:
    {
        if (dr == 0 || dc == 0)
        {
            int stepRow = (dr == 0) ? 0 : (dr / abs(dr));
            int stepCol = (dc == 0) ? 0 : (dc / abs(dc));
            int r = piece->row + stepRow;
            int c = piece->col + stepCol;
            while (r != destRow || c != destCol)
            {
                for (auto &p : pieces)
                    if (p->row == r && p->col == c)
                        return false;
                r += stepRow;
                c += stepCol;
            }
            return true;
        }
        else if (abs(dr) == abs(dc))
        {
            int stepRow = (dr > 0) ? 1 : -1;
            int stepCol = (dc > 0) ? 1 : -1;
            int r = piece->row + stepRow;
            int c = piece->col + stepCol;
            while (r != destRow && c != destCol)
            {
                for (auto &p : pieces)
                    if (p->row == r && p->col == c)
                        return false;
                r += stepRow;
                c += stepCol;
            }
            return true;
        }
        return false;
    }

    case PieceType::Knight:
        return (abs(dr) == 2 && abs(dc) == 1) || (abs(dr) == 1 && abs(dc) == 2);

    case PieceType::King:
        return (abs(dr) <= 1 && abs(dc) <= 1) || (abs(dc) == 2 && dr == 0);
    }
    return false;
}


sf::Vector2i getBoardPosition(sf::Vector2i mousePos)
{
    return {mousePos.x / squareSize, mousePos.y / squareSize};
}


int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 800), "Chess Game");

    std::vector<std::unique_ptr<Piece>> pieces;

    for (int i = 0; i < 8; ++i)
    {
        pieces.push_back(std::make_unique<Piece>(PieceType::Pawn, PieceColor::White, 6, i));
        pieces.push_back(std::make_unique<Piece>(PieceType::Pawn, PieceColor::Black, 1, i));
    }


    pieces.push_back(std::make_unique<Piece>(PieceType::Rook, PieceColor::White, 7, 0));
    pieces.push_back(std::make_unique<Piece>(PieceType::Rook, PieceColor::White, 7, 7));
    pieces.push_back(std::make_unique<Piece>(PieceType::Rook, PieceColor::Black, 0, 0));
    pieces.push_back(std::make_unique<Piece>(PieceType::Rook, PieceColor::Black, 0, 7));


    pieces.push_back(std::make_unique<Piece>(PieceType::Knight, PieceColor::White, 7, 1));
    pieces.push_back(std::make_unique<Piece>(PieceType::Knight, PieceColor::White, 7, 6));
    pieces.push_back(std::make_unique<Piece>(PieceType::Knight, PieceColor::Black, 0, 1));
    pieces.push_back(std::make_unique<Piece>(PieceType::Knight, PieceColor::Black, 0, 6));


    pieces.push_back(std::make_unique<Piece>(PieceType::Bishop, PieceColor::White, 7, 2));
    pieces.push_back(std::make_unique<Piece>(PieceType::Bishop, PieceColor::White, 7, 5));
    pieces.push_back(std::make_unique<Piece>(PieceType::Bishop, PieceColor::Black, 0, 2));
    pieces.push_back(std::make_unique<Piece>(PieceType::Bishop, PieceColor::Black, 0, 5));


    pieces.push_back(std::make_unique<Piece>(PieceType::Queen, PieceColor::White, 7, 3));
    pieces.push_back(std::make_unique<Piece>(PieceType::Queen, PieceColor::Black, 0, 3));

    pieces.push_back(std::make_unique<Piece>(PieceType::King, PieceColor::White, 7, 4));
    pieces.push_back(std::make_unique<Piece>(PieceType::King, PieceColor::Black, 0, 4));

    PieceColor currentTurn = PieceColor::White;
    Piece *draggedPiece = nullptr;
    sf::Vector2f dragOffset;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2i boardPos = getBoardPosition({event.mouseButton.x, event.mouseButton.y});
                for (auto &piece : pieces)
                {
                    if (piece->row == boardPos.y && piece->col == boardPos.x && piece->color == currentTurn)
                    {
                        draggedPiece = piece.get();
                        draggedPiece->possibleMoves.clear();
                        for (int r = 0; r < 8; ++r)
                            for (int c = 0; c < 8; ++c)
                                if (isMoveLegal(draggedPiece, r, c, pieces))
                                    draggedPiece->possibleMoves.push_back({c, r});
                        dragOffset = sf::Vector2f(event.mouseButton.x - draggedPiece->sprite.getPosition().x,
                                                  event.mouseButton.y - draggedPiece->sprite.getPosition().y);
                        break;
                    }
                }
            }

            
            if (event.type == sf::Event::MouseMoved && draggedPiece)
                draggedPiece->sprite.setPosition(event.mouseMove.x - dragOffset.x, event.mouseMove.y - dragOffset.y);

            
            if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left && draggedPiece)
            {
                sf::Vector2i boardPos = getBoardPosition({event.mouseButton.x, event.mouseButton.y});
                int row = boardPos.y, col = boardPos.x;

                if (isMoveLegal(draggedPiece, row, col, pieces))
                {
                    for (auto it = pieces.begin(); it != pieces.end(); ++it)
                    {
                        if ((*it)->row == row && (*it)->col == col && (*it)->color != draggedPiece->color)
                        {
                            pieces.erase(it);
                            break;
                        }
                    }
                    draggedPiece->moveTo(row, col);

                    // Pawn promotion
                    if (draggedPiece->type == PieceType::Pawn &&
                        ((draggedPiece->color == PieceColor::White && row == 0) ||
                         (draggedPiece->color == PieceColor::Black && row == 7)))
                    {
                        std::string choice;
                        std::cout << "Promote pawn to (Q/R/B/N): ";
                        std::cin >> choice;
                        PieceType newType = PieceType::Queen;
                        std::string newFile = (draggedPiece->color == PieceColor::White) ? "../assets/pieces/w_queen.png" : "../assets/pieces/b_queen.png";
                        if (choice == "R" || choice == "r")
                        {
                            newType = PieceType::Rook;
                            newFile = (draggedPiece->color == PieceColor::White) ? "../assets/pieces/w_rook.png" : "../assets/pieces/b_rook.png";
                        }
                        else if (choice == "B" || choice == "b")
                        {
                            newType = PieceType::Bishop;
                            newFile = (draggedPiece->color == PieceColor::White) ? "../assets/pieces/w_bishop.png" : "../assets/pieces/b_bishop.png";
                        }
                        else if (choice == "N" || choice == "n")
                        {
                            newType = PieceType::Knight;
                            newFile = (draggedPiece->color == PieceColor::White) ? "../assets/pieces/w_knight.png" : "../assets/pieces/b_knight.png";
                        }
                        draggedPiece->type = newType;
                        draggedPiece->setTexture(newFile);
                    }

                    currentTurn = (currentTurn == PieceColor::White) ? PieceColor::Black : PieceColor::White;
                }
                else
                    draggedPiece->updateSpritePosition();

                draggedPiece = nullptr;
            }
        }


        window.clear(sf::Color::White);

  
        for (int r = 0; r < 8; ++r)
            for (int c = 0; c < 8; ++c)
            {
                sf::RectangleShape square(sf::Vector2f(squareSize, squareSize));
                square.setPosition(c * squareSize, r * squareSize);
                if ((r + c) % 2 == 0)
                    square.setFillColor(sf::Color(240, 217, 181));
                else
                    square.setFillColor(sf::Color(181, 136, 99));
                window.draw(square);
            }

      
        if (draggedPiece)
        {
            for (auto &pos : draggedPiece->possibleMoves)
            {
                sf::CircleShape marker(15);
                marker.setFillColor(sf::Color(0, 255, 0, 120)); 
                marker.setPosition(pos.x * squareSize + 35, pos.y * squareSize + 35);
                window.draw(marker);
            }
        }

      
        for (auto &piece : pieces)
            window.draw(piece->sprite);
        
        if (draggedPiece)
        {
            for (auto &move : draggedPiece->possibleMoves)
            {
                int c = move.x;
                int r = move.y;
                bool isCapture = false;
                for (auto &p : pieces)
                    if (p->row == r && p->col == c && p->color != draggedPiece->color)
                        isCapture = true;

                sf::CircleShape highlight(squareSize / 6);
                highlight.setFillColor(isCapture ? sf::Color(255, 0, 0, 150)
                                                 : sf::Color(0, 255, 0, 120));
                highlight.setPosition(c * squareSize + squareSize / 3,
                                      r * squareSize + squareSize / 3);
                window.draw(highlight);
            }
        }

        window.display();
    }

    return 0;
}

