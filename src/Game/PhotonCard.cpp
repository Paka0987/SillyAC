#include "PhotonCard.hpp"
#include "RoomHost.hpp"

#include <cstddef>
#include <cstdint>

namespace Silly {
    using namespace Game;

    namespace {
        using Text = BNM::Structures::Mono::String;
        using Table = BNM::Structures::Mono::Dictionary<Il2CppObject*, Il2CppObject*>;

        constexpr std::size_t kMostProperties = 12;
        constexpr std::size_t kLongestText = 32;

        struct Actor {
            bool known = false;
            std::int32_t number = 0;
        };

        std::string Plain(const std::string& text) {
            std::string plain;
            for (const char letter : text) {
                if (plain.size() == kLongestText) break;
                if (letter >= ' ' && letter <= '~' && letter != '<' && letter != '>') plain += letter;
            }
            return plain.empty() ? "?" : plain;
        }

        std::string Describe(Il2CppObject* value) {
            static BNM::Method<Text*> format = BNM::Class("System", "String").GetMethod("Format", {"format", "arg0"});
            Text* text = value && format.IsValid() ? format(BNM::CreateMonoString("{0}"), value) : nullptr;
            return text ? Plain(text->str()) : "?";
        }

        Il2CppObject* Find(Il2CppObject* client, std::int32_t number) {
            static BNM::Method<Il2CppObject*> current = BNM::Class("Photon.Realtime", "RealtimeClient").GetMethod("get_CurrentRoom", 0);
            static BNM::Method<Il2CppObject*> find = BNM::Class("Photon.Realtime", "Room").GetMethod("GetPlayer", 2);
            if (!client || !current.IsValid() || !find.IsValid()) return nullptr;
            Il2CppObject* room = current[client]();
            return room ? find[room](number, false) : nullptr;
        }

        std::optional<PhotonCard> Read(Il2CppObject* person) {
            static const BNM::Class type("Photon.Realtime", "Player");
            static BNM::Method<Text*> nickname = type.GetMethod("get_NickName", 0);
            static BNM::Method<Table*> properties = type.GetMethod("get_CustomProperties", 0);
            if (!person || !nickname.IsValid() || !properties.IsValid()) return std::nullopt;
            PhotonCard card;
            if (Text* name = nickname[person]()) card.nickname = name->str();
            const Table* table = properties[person]();
            if (!table || !table->entries) return card;
            for (int i = 0; i < table->count && card.properties.size() < kMostProperties; ++i) {
                const auto& entry = table->entries->m_Items[i];
                if (entry.key) card.properties.emplace_back(Describe(entry.key), Describe(entry.value));
            }
            return card;
        }

        Il2CppObject* VoiceClient() {
            static const BNM::Class manager = Game::Find("NetworkSessionManager");
            static BNM::Method<::Component*> current = manager.GetMethod("get_current", 0);
            static BNM::Method<::Component*> voice = manager.GetMethod("get_voiceClient", 0);
            static BNM::Method<Il2CppObject*> client = BNM::Class("Photon.Voice.Unity", "VoiceConnection").GetMethod("get_Client", 0);
            if (!current.IsValid() || !voice.IsValid() || !client.IsValid()) return nullptr;
            ::Component* session = current();
            ::Component* line = session && session->Alive() ? voice[session]() : nullptr;
            return line && line->Alive() ? client[line]() : nullptr;
        }

        void AddKeys(std::set<std::string>& keys, Il2CppObject* client) {
            static BNM::Field<Il2CppObject*> self = BNM::Class("Photon.Realtime", "RealtimeClient").GetField("LocalPlayer");
            const std::optional<PhotonCard> card = client && self.IsValid() ? Read(self[client]()) : std::nullopt;
            if (!card) return;
            for (const auto& [key, value] : card->properties) keys.insert(key);
        }
    }

    std::optional<PhotonCard> PhotonCard::InRoom(NetPlayer* person) {
        static BNM::Method<Actor> actor = BNM::Class("Fusion", "NetworkRunner").GetMethod("GetPlayerActorId", 1);
        Il2CppObject* runner = NetPlayer::Runner();
        if (!runner || !actor.IsValid()) return std::nullopt;
        const Actor found = actor[runner](RoomHost::NumberOf(person));
        return found.known ? Read(Find(RoomHost::Client(runner), found.number)) : std::nullopt;
    }

    std::optional<PhotonCard> PhotonCard::InVoice(NetPlayer* person) {
        static BNM::Field<::Component*> speaker = NetPlayer::Type().GetField("_speaker");
        static BNM::Method<Il2CppObject*> link = BNM::Class("Photon.Voice.Unity", "Speaker").GetMethod("get_RemoteVoice", 0);
        static BNM::Field<std::int32_t> number = BNM::Class("Photon.Voice.Unity", "RemoteVoiceLink").GetField("PlayerId");
        if (!speaker.IsValid() || !link.IsValid() || !number.IsValid()) return std::nullopt;
        ::Component* mouth = speaker[person]();
        Il2CppObject* heard = mouth && mouth->Alive() ? link[mouth]() : nullptr;
        return heard ? Read(Find(VoiceClient(), number[heard]())) : std::nullopt;
    }

    std::set<std::string> PhotonCard::MyKeys() {
        std::set<std::string> keys;
        Il2CppObject* runner = NetPlayer::Runner();
        if (runner) AddKeys(keys, RoomHost::Client(runner));
        AddKeys(keys, VoiceClient());
        return keys;
    }
}
