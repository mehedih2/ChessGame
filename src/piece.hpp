#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

enum class PieceType { Pawn, Rook, Knight, Bishop, Queen, King };
enum class PieceColor { White, Black };

class Piece {
public:
    PieceType type;
    PieceColor color;
    int row, col;  // Board coordinates
    sf::Sprite sprite;
    sf::Texture texture;
    std::vector<sf::Vector2i> possibleMoves;

    // Constructor
    Piece(PieceType t, PieceColor c, int r, int c2)
        : type(t), color(c), row(r), col(c2) 
    {
        loadTexture(getTextureFile());
        updateSpritePosition();
    }

    // Move the piece to a new board square
    void moveTo(int r, int c2) {
        row = r;
        col = c2;
        updateSpritePosition();
    }

    // Update the sprite’s position according to row/col
    void updateSpritePosition() {
        sprite.setPosition(static_cast<float>(col * 100), static_cast<float>(row * 100));
    }

    // Set texture from a new file (for pawn promotion)
    void setTexture(const std::string& path) {
        loadTexture(path);
        updateSpritePosition();
    }

private:
    // Load texture from file with fallback to missing.png
    void loadTexture(const std::string& path) {
        if (!texture.loadFromFile(path)) {
            // Fallback image if file is missing
            texture.loadFromFile("../assets/pieces/missing.png"); // <- fixed path
        }
        sprite.setTexture(texture);
    }

    // Return the default texture file path for this piece
    std::string getTextureFile() {
        std::string folder = "../assets/pieces/"; // <- fixed path
        std::string colorStr = (color == PieceColor::White) ? "w_" : "b_";
        std::string typeStr;
        switch (type) {
            case PieceType::Pawn:   typeStr = "pawn.png";   break;
            case PieceType::Rook:   typeStr = "rook.png";   break;
            case PieceType::Knight: typeStr = "knight.png"; break;
            case PieceType::Bishop: typeStr = "bishop.png"; break;
            case PieceType::Queen:  typeStr = "queen.png";  break;
            case PieceType::King:   typeStr = "king.png";   break;
        }
        return folder + colorStr + typeStr;
    }
};
