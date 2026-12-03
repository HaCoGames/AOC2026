#!/usr/bin/env ruby

map = "roygbv"

if __FILE__ == $0
  robot_position = 0
  puts "Enter the robot program here: "
  program_input = gets.chomp

  program_input.each_char do |character|
    next unless map.include?(character)
    if character == map[robot_position % 6]
      robot_position += 1
    end
    while character != map[robot_position % 6]
      robot_position += 1
    end
  end

  puts "The robot had to do #{robot_position} moves"

end

