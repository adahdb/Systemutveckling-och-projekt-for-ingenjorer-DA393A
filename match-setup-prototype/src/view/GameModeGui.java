/**
 * Author: Adnan Alahdab
 * Date: Before Sprint1
 */

package view;

import javax.swing.*;
import java.awt.event.ActionEvent;
import java.util.List;

/**
 * GameModeGui is a setup interface that allows the host of the game to configure the match.
 * Depending on what the host selects, new windows will be opened with different options and functionality.
 */
public class GameModeGui {
    private JFrame frame;
    private JLabel l1;
    private JButton btn1;
    private JButton btn2;
    private JButton btn3;

    /**
     * Creates a new GameModeGui window and initializes all components.
     */
    public GameModeGui() {
        createFrame();
        createLabel();
        createButton();
        showFrame();
    }

    /**
     * Creates the main window (JFrame) and sets its basic properties.
     */
    private void createFrame() {
        frame = new JFrame();
        frame.setSize(500, 500);
        frame.setLayout(null);
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setLocationRelativeTo(null);
    }

    /**
     * Creates and adds a label instructing the user to select a game mode.
     */
    private void createLabel() {
        l1 = new JLabel("Select GameMode");
        l1.setBounds(200, 100, 200, 100);
        frame.add(l1);
    }

    /**
     * Creates the buttons for different game modes (FFA, 2v2, 1v1),
     * sets their positions, and adds action listeners to them.
     */
    private void createButton() {
        btn1 = new JButton("FFA");
        btn2 = new JButton("2v2");
        btn3 = new JButton("1v1");
        btn1.setBounds(150, 300, 220, 50);
        btn2.setBounds(150, 240, 220, 50);
        btn3.setBounds(150, 180, 220, 50);

        btn1.addActionListener((ActionEvent e) -> {
            new PlayerInputGUI(4, this::handlePlayers);
            frame.dispose();
        });

        btn2.addActionListener((ActionEvent e) -> {
            new PlayerInputGUI(4, this::handlePlayers);
            frame.dispose();
        });

        btn3.addActionListener((ActionEvent e) -> {
            new PlayerInputGUI(2, this::handlePlayers);
            frame.dispose();
        });

        frame.add(btn1);
        frame.add(btn2);
        frame.add(btn3);
    }

    /**
     * Makes the main window visible to the user.
     */
    private void showFrame() {
        frame.setVisible(true);
    }

    /**
     * Handles collected player data from PlayerInputGUI.
     *
     * @param players a list of PlayerData containing information about each player.
     */
    private void handlePlayers(List<PlayerInputGUI.PlayerData> players) {
        // Here you can forward the player data to the leaderboard
        // For example: new LeaderboardGUI(players);
        System.out.println("Players ready:");
        for (PlayerInputGUI.PlayerData player : players) {
            System.out.println(player.getName() + " - " + player.getCar());
        }
    }
}
