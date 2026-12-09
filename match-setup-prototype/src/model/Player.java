package model;

import java.util.Scanner;

//Class to store player specific data
public class Player {
    Scanner scanner = new Scanner(System.in);

    //Attributes
    private String name;
    private int eiminations;
    private Car car;

    public void Player(String name){
        this.name = name;
    }
    //Setters
    public void setEiminations(int eiminations) {
        this.eiminations = eiminations;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setCar(Car car) {
        this.car = car;
    }

    //Getters
    public int getEiminations() {
        return eiminations;
    }

    public String getName() {
        System.out.println("Ange namn: ");
        name = scanner.nextLine();
        return name;
    }

    public Car getCar() {
        return car;
    }

}
