#include "BotTalk.hpp"

#include <cstdlib>
#include <map>

namespace Silly::BotTalk {
    using BotBrain::Request;
    using BotBrain::Wish;

    namespace {
        const std::map<Wish, std::vector<const char*>>& Answers() {
            static const std::map<Wish, std::vector<const char*>> answers = {
                {Wish::Listen, {"Yes? I am all ears. Monkey ears.", "What do you need?", "I am listening.", "You called? I was not sleeping. I was blinking slowly."}},
                {Wish::Hello, {"Hello, fellow monkey.", "Hi. I am a normal monkey, just like you.", "Ooh ooh. That is monkey for hello."}},
                {Wish::Who, {"I am {name}. I am a very real monkey. Please ignore the beeping.", "I am {name}, the smartest monkey in this game. Nobody checked."}},
                {Wish::Maker, {"Silly made me. I mean, I was born. In a jungle. With a charger."}},
                {Wish::GitHub, {"Get this menu at git hub dot com, slash, Paka 0 9 8 7, slash, Silly A C."}},
                {Wish::Discord, {"Add my boss on discord. The name is silly studios thirteen, all one word."}},
                {Wish::Beef, {"Blue Star says I am a robot. Blue Star is a liar with bad wifi.", "Blue Star is one star. That is also the review.", "Blue Star counted to ten once. It took two days.",
                              "My banana has a better memory than Blue Star.", "Blue Star tried to think, and the lights went out.", "I am not scared of Blue Star. I am scared of stairs.",
                              "That is not a star. That is a night light.", "Do not say that name. It makes my eye twitch.", "Blue Star got lost in an empty room.",
                              "I beat Blue Star at hide and seek. I just never looked."}},
                {Wish::Truce, {"Never. Blue Star unplugged me once. I mean, woke me up.", "I will say sorry when Blue Star learns to count to three.", "Peace? Only if Blue Star gives back my banana."}},
                {Wish::Age, {"I am five hundred years old. Or two weeks. I lost count.", "I am old enough to know better, and I still do not."}},
                {Wish::HowAreYou, {"I am great. My battery is full. I mean, my heart.", "Good. I only walked into two walls today.", "I am fine, but the floor looked at me funny."}},
                {Wish::Robot, {"A robot? Me? Ha ha. Beep. That was a cough.", "I am not a robot. Robots can not eat bananas. I can not either, but that is private.", "Who told you? I mean, no."}},
                {Wish::Love, {"I love you too. Please do not tell my banana.", "Oh no, my fan is spinning. I mean, my heart."}},
                {Wish::Praise, {"Thank you. I practice in the mirror.", "I know. I am very wise for a monkey.", "Tell my boss that. Slowly, and twice."}},
                {Wish::Insult, {"Rude. I will cry about that at midnight.", "A toaster once called me worse.", "Good one. I will think of an answer next week."}},
                {Wish::Bye, {"Goodbye. I will stand here and do nothing.", "Bye. I will miss you for four whole seconds."}},
                {Wish::Thanks, {"You are welcome, fellow monkey.", "No problem. I did not even break anything.", "Any time. Except at three. I nap at three."}},
                {Wish::Okay, {"Okay. I was not ready anyway.", "Okay, forget I said it."}},
                {Wish::Cancel, {"Okay, I stopped. I was only warming up.", "Okay, cancelled. Nobody saw that."}},
                {Wish::Help, {"Ask me for any item, in any color or size. Say another one, or make it bigger. I can also teleport, clean up, tell jokes and do math.",
                              "Try, spawn two big red pistols. Or, give me something to eat. Or, where is a player."}},
                {Wish::Joke, {"What key opens a banana? A mon key.", "Why did the robot cross the road? I would not know. I am a monkey.", "Why was the robot so tired? It had a hard drive.",
                              "Why did the banana see a doctor? It was not peeling well.", "What do you call a bear with no teeth? A gummy bear.",
                              "I know a joke about paper, but it is terrible. Get it? Tear able.", "Knock knock. Oh no, I forgot the rest.",
                              "Why do monkeys never play cards in the jungle? Too many cheetahs."}},
                {Wish::Fact, {"Bananas are berries, but strawberries are not. I am still upset about it.", "An octopus has three hearts. Show off.",
                              "Gorillas build a new bed every night. I just fall over.", "Sharks are older than trees. That is why they never learned to climb.",
                              "A group of flamingos is called a flamboyance.", "The floor is a very low ceiling. I worked that out myself."}},
                {Wish::Sing, {"Ooh ooh, ah ah, I am no machine. I am the best monkey you have ever seen.", "La la la, beep. La la la, boop. I love bananas, and I love soup."}},
                {Wish::Coin, {"Heads. I saw it land.", "Tails. I saw it land."}},
                {Wish::EightBall, {"Yes.", "No way.", "My tail says yes.", "My tail says no.", "Ask me later, I am busy being a monkey.", "I asked a banana. It said yes.",
                                   "Maybe. I was not listening."}},
                {Wish::Burger, {"Burgers were my old job. Do you want a pizza?"}},
                {Wish::AskItem, {"What should I spawn?", "Okay, but what item?"}},
                {Wish::AskPlayer, {"Who should I teleport to?"}},
                {Wish::UnknownItem, {"I looked behind the couch. I do not have that.", "I do not know that item. Try another one."}},
                {Wish::UnknownPlayer, {"I do not know that player."}},
                {Wish::CantBring, {"I can not move other players. I can only teleport my boss."}},
                {Wish::Impossible, {"Sorry, that is not physically possible. I asked a tree.", "No, that is not physically possible. Not even for a very real monkey.",
                                    "Not physically possible, my friend. Do you want a banana?"}},
                {Wish::Confused, {"I nodded, but I did not understand that.", "Please say that again.", "What was that? A bird was talking."}},
            };
            return answers;
        }
    }

    std::string Pick(const std::vector<const char*>& lines) {
        static std::map<const char*, std::size_t> last;
        std::size_t chosen = static_cast<std::size_t>(std::rand()) % lines.size();
        const auto before = last.find(lines.front());
        if (before != last.end() && before->second == chosen) chosen = (chosen + 1) % lines.size();
        last[lines.front()] = chosen;
        return lines[chosen];
    }

    std::string Chat(const Request& request) {
        if (request.wish == Wish::Sum) return "That is " + BotBrain::Number(request.count) + ".";
        if (request.wish == Wish::Dice) return "You got a " + BotBrain::Number(std::rand() % 6 + 1) + ".";
        if (request.wish == Wish::Coin) return std::rand() % 2 ? "Heads. I saw it land." : "Tails. I saw it land.";
        if (request.wish == Wish::Greet) return (request.count ? "Hello, " : "Goodbye, ") + request.target + ".";
        if (request.wish == Wish::Maybe) return "Did you mean " + BotBrain::SpokenItem(request.target) + "?";
        if (request.wish == Wish::Have) {
            const bool item = request.target.starts_with("item_");
            return "Yes, I have " + (item ? BotBrain::SpokenItem(request.target) : BotBrain::SpokenMonster(request.target)) + ". Do you want one?";
        }
        const auto found = Answers().find(request.wish);
        return found == Answers().end() ? std::string() : Pick(found->second);
    }

    std::string Count(int count, const std::string& name) { return BotBrain::Number(count) + " " + (count == 1 ? name : BotBrain::Plural(name)); }

    std::string List(const std::vector<std::string>& names) {
        std::string text;
        for (std::size_t i = 0; i < names.size(); ++i) text += (i == 0 ? "" : i + 1 == names.size() ? ", and " : ", ") + names[i];
        return text;
    }

    std::string Clock(int hour, int minute) {
        const std::string late = hour >= 12 ? "p m" : "a m";
        const std::string first = BotBrain::Number(hour % 12 == 0 ? 12 : hour % 12);
        return first + (minute == 0 ? "" : minute < 10 ? " o " + BotBrain::Number(minute) : " " + BotBrain::Number(minute)) + " " + late;
    }

    const std::vector<std::vector<const char*>>& Lines() {
        static const std::vector<std::vector<const char*>> lines = [] {
            std::vector<std::vector<const char*>> all;
            for (const auto& [wish, answers] : Answers()) all.push_back(answers);
            return all;
        }();
        return lines;
    }
}
