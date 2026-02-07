# Terminal Fishing Game

A text-based fishing game written in C featuring location-based fish spawning, an upgrade progression system, and persistent save data.

## Features

- **Multiple Fishing Locations** - Unlock new areas by upgrading your boat
- **Equipment Progression** - Upgrade your fishing pole to catch rarer fish
- **Dynamic Fish System** - Location-based spawn tables with weighted rarity probabilities
- **Inventory Management** - Catch, store, and sell fish at the shop
- **Save/Load System** - Your progress persists between sessions
- **Custom Terminal Input** - Non-blocking character-by-character input using termios

## Building and Running

### Requirements
- Linux (uses termios for terminal control)
- GCC or compatible C compiler
- Make

### Installation

```bash
git clone https://github.com/liamshiley/fishing-game.git
cd fishing-game
make
./fishing_game
```

## How to Play

### Controls
- Navigate menus using number keys
- Press `q` to quit most screens
- Follow on-screen prompts for input

### Game Loop
1. **Fish** - Cast your line at different locations to catch fish
2. **Sell** - Take your catch to the shop and sell for money
3. **Upgrade** - Buy better poles and boats to access new areas and rarer fish
4. **Repeat** - Build your collection and max out your equipment

### Tips
- Different locations have different fish
- Higher rarity fish are worth more money
- Upgrade your pole to improve catch rates on rare fish
- Your inventory has limited space - sell fish regularly

## Project Structure

```
fishing-game/
├── src/           # Source files (.c and .h)
├── Makefile       # Build configuration
├── .gitignore     # Git ignore rules
└── README.md      # This file
```

## Technical Highlights

- **Custom Terminal Handling** - Uses termios to disable canonical mode and echo for real-time input
- **Modular Design** - Separated concerns across display, game state, fishing mechanics, inventory, location, shop, and pole systems
- **Weighted Randomization** - Fish spawn probabilities based on location and pole level
- **State Persistence** - Game state serialization to disk

## Development

### Build Commands

```bash
make           # Build the game
make clean     # Remove build artifacts
make rebuild   # Clean and build
make run       # Build and run
```

### Code Organization

- `main.c` - Game loop and menu system
- `fishing.c/h` - Fish generation and catch mechanics
- `game_state.c/h` - Save/load and state management
- `inventory.c/h` - Fish storage system
- `location.c/h` - Location data and unlocking
- `shop.c/h` - Upgrade purchasing and fish selling
- `pole.c/h` - Pole stats and progression
- `fish.c/h` - Fish data structures
- `display.c/h` - ASCII art and UI rendering

## License

MIT License - feel free to use this code for learning or your own projects.

## Author
Liam Shiley

Built to practice C programming, memory management, and terminal-based UI development.