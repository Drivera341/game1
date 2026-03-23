#include "typewriter.h"

//This function simulates a typewriter effect by printing each character of the string with a delay.
void typewriter(const string& text, int delay_ms)
{
    for (char c : text)
    {
        cout << c << flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
    }
}

//This function plays a music file using SFML's music class.
void playMusic(const std::string& filePath) {
    static sf::Music music;
    if (music.openFromFile(filePath)) {
        music.play();
    } else {
        std::cerr << "Error: Could not load music file: " << filePath << std::endl;
    }
}

//This function loops the music file until the specified condition is met.
void loopMusic(const std::string& filePath, std::function<bool()> isInSection) {
    static sf::Music music;
    static std::string currentTrack;

    if (currentTrack != filePath) {
        if (!music.openFromFile(filePath)) {
            std::cerr << "Error: Could not load music file: " << filePath << std::endl;
            return;
        }
        currentTrack = filePath;
        music.play();
    }

    //Loop the music while the condition is true
    while (isInSection()) {
        if (music.getStatus() == sf::SoundSource::Status::Stopped) {
            music.play(); // Restart the music if it has stopped
        }
        sf::sleep(sf::milliseconds(100)); // Avoid busy-waiting
    }

    music.stop(); // Stop the music when exiting the section
}
