package controller;

import java.io.IOException;
import java.net.ServerSocket;
import java.net.Socket;
import java.util.HashMap;

public class MyServer {

    private HashMap<String, Integer> healthMap = new HashMap<>();
    public void socket () {
        try{
            ServerSocket serverSocket = new ServerSocket(5000);
            System.out.println("Server ingån på port 5000....");

            while (true) {
                Socket clientSocket = serverSocket.accept();
                System.out.println("Bil har anslutit" + clientSocket.getInetAddress());

                HandleClient clientHandler = new HandleClient(clientSocket);
                clientHandler.start();
            }
        } catch (IOException e) {
            System.out.println("fel: "+ e.getMessage());
        }
    }

    // Metod för att ta emot ett krockmeddelande
    public void handleCrashMessage(String message) {
        // Exempelmeddelande: "BIL1:KROCK:LEFT"
        String[] parts = message.split(":");
        if (parts.length != 3) return;

        String carId = parts[0];
        String event = parts[1];
        String direction = parts[2];

        if (!event.equals("KROCK")) return;


        if (!direction.equals("FRONT")) {
            int currentHealth = healthMap.get(carId);
            int newHealth = Math.max(currentHealth - 10, 0); // förhindra negativt
            healthMap.put(carId, newHealth);
        }

        // Debug
        System.out.println(carId + " har nu " + healthMap.get(carId) + "% hälsa");
    }

    public int getHealth(String carId) {
        return healthMap.getOrDefault(carId, 100);
    }

}
