package view;

import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.util.ArrayList;
import java.util.List;

public class PlayerInputGUI extends JFrame {
    private final List<JTextField> nameFields = new ArrayList<>();
    private final List<JComboBox<String>> carSelectors = new ArrayList<>();
    private final JButton submitButton = new JButton("Start Match");
    private final List<PlayerData> playerDataList = new ArrayList<>();

    public PlayerInputGUI(int numberOfPlayers, PlayerInputCallback callback) {
        setTitle("Spelarinmatning");
        setSize(600, numberOfPlayers * 120 + 100);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLocationRelativeTo(null);

        JPanel panel = new JPanel();
        panel.setLayout(new GridBagLayout());
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(10, 10, 10, 10); // Marginal runt varje komponent
        gbc.fill = GridBagConstraints.HORIZONTAL;

        String[] availableCars = {"Bil 1", "Bil 2", "Bil 3", "Bil 4"};

        for (int i = 0; i < numberOfPlayers; i++) {
            int row = i * 2;

            // Namn
            gbc.gridx = 0;
            gbc.gridy = row;
            panel.add(new JLabel("Spelare " + (i + 1) + " || Namn:"), gbc);

            gbc.gridx = 1;
            JTextField nameField = new JTextField();
            nameFields.add(nameField);
            panel.add(nameField, gbc);

            // Bilval
            gbc.gridx = 0;
            gbc.gridy = row + 1;
            panel.add(new JLabel("Välj bil:"), gbc);

            gbc.gridx = 1;
            JComboBox<String> carSelector = new JComboBox<>(availableCars);
            carSelectors.add(carSelector);
            panel.add(carSelector, gbc);
        }

        // Submit-knapp längst ner
        gbc.gridx = 0;
        gbc.gridy = numberOfPlayers * 2;
        gbc.gridwidth = 2;
        gbc.anchor = GridBagConstraints.CENTER;
        panel.add(submitButton, gbc);

        submitButton.addActionListener((ActionEvent e) -> {
            for (int i = 0; i < numberOfPlayers; i++) {
                String name = nameFields.get(i).getText();
                String car = (String) carSelectors.get(i).getSelectedItem();
                playerDataList.add(new PlayerData(name, car));
            }
            callback.onPlayersReady(playerDataList);
            dispose();
        });

        add(panel);
        setVisible(true);
    }

    public interface PlayerInputCallback {
        void onPlayersReady(List<PlayerData> players);
    }

    public static class PlayerData {
        private final String name;
        private final String car;

        public PlayerData(String name, String car) {
            this.name = name;
            this.car = car;
        }

        public String getName() {
            return name;
        }

        public String getCar() {
            return car;
        }
    }
}
