package controller;
import view.*;

//TODO
// Implement functionality

public class Controller {
    private GameModeGui gameModeGui;
    public Controller() {
        createAndShowGamemodeGUI();
    }

    private void createAndShowGamemodeGUI() {
        gameModeGui = new GameModeGui();
    }

}
