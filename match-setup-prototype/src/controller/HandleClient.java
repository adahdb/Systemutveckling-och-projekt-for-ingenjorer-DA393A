package controller;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.net.Socket;

public class HandleClient implements Runnable {
    private final Socket socket;
//    private final Buffer<Integer> clientBuffer = new Buffer<>();

    public HandleClient(Socket socket){
        this.socket = socket;
    }


    public void start(){
        Thread thread = new Thread(this);
        thread.start();

    }

    @Override
    public void run() {
        try(
                BufferedReader in = new BufferedReader(new InputStreamReader(socket.getInputStream()))) {
                    String message;
        while ((message = in.readLine()) != null) {
                        System.out.println("Meddelanden från bil: " + message);
                        //Här kan vi lägga in egenskaper
                    }
                } catch(IOException e) {
            System.out.println("Anslutning stängdes!");
        };

    }
}
