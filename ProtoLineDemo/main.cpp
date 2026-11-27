// ProtoLineDemo — тестова консольна програма:
//   1) PackLine()    бере сирі координати лінії і серіалізує їх у protobuf (байти)
//   2) ConsumeLine() отримує ці байти, декодує і логує в текстовому вигляді

#include <chrono>
#include <cstdint>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "line.pb.h"  // згенерується protoc з proto/line.proto

// ---------- Сирі дані (те, що є в програмі "до" protobuf) ----------
struct RawPoint {
    double x;
    double y;
};

struct RawLine {
    std::string name;
    std::vector<RawPoint> points;
    uint32_t colorRgba;
    double width;
};

// ---------- Простенький логер ----------
static std::string Now() {
    using namespace std::chrono;
    auto tp = system_clock::now();
    auto ms = duration_cast<milliseconds>(tp.time_since_epoch()) % 1000;
    std::time_t t = system_clock::to_time_t(tp);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream os;
    os << std::put_time(&tm, "%H:%M:%S") << '.' << std::setw(3) << std::setfill('0') << ms.count();
    return os.str();
}

static void Log(const std::string& tag, const std::string& msg) {
    std::cout << "[" << Now() << "] [" << tag << "] " << msg << std::endl;
}

static std::string ToHex(const std::string& bytes) {
    std::ostringstream os;
    for (size_t i = 0; i < bytes.size(); ++i) {
        os << std::hex << std::setw(2) << std::setfill('0')
           << (static_cast<unsigned>(static_cast<unsigned char>(bytes[i])));
        if (i + 1 < bytes.size()) os << ' ';
    }
    return os.str();
}

// ---------- 1. Пакування: сирі дані -> protobuf-байти ----------
std::string PackLine(const RawLine& raw) {
    geometry::Line msg;
    msg.set_name(raw.name);
    msg.set_color_rgba(raw.colorRgba);
    msg.set_width(raw.width);
    msg.set_timestamp_ms(std::chrono::duration_cast<std::chrono::milliseconds>(
                             std::chrono::system_clock::now().time_since_epoch())
                             .count());

    for (const auto& p : raw.points) {
        geometry::Point* pt = msg.add_points();
        pt->set_x(p.x);
        pt->set_y(p.y);
    }

    std::string bytes;
    if (!msg.SerializeToString(&bytes)) {
        Log("PACK", "ERROR: serialization failed");
        return {};
    }

    Log("PACK", "Packed line '" + raw.name + "' with " + std::to_string(raw.points.size()) +
                    " points into " + std::to_string(bytes.size()) + " bytes");
    return bytes;
}

// ---------- 2. Споживання: protobuf-байти -> декодування -> текстовий лог ----------
void ConsumeLine(const std::string& bytes) {
    Log("RECV", "Got " + std::to_string(bytes.size()) + " bytes: " + ToHex(bytes));

    geometry::Line msg;
    if (!msg.ParseFromString(bytes)) {
        Log("RECV", "ERROR: failed to parse protobuf");
        return;
    }

    std::ostringstream os;
    os << std::fixed << std::setprecision(3);
    os << "Line name   : " << msg.name() << "\n"
       << "  color     : 0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0')
       << msg.color_rgba() << std::dec << std::nouppercase << std::setfill(' ') << "\n"
       << "  width     : " << msg.width() << "\n"
       << "  timestamp : " << msg.timestamp_ms() << " ms\n"
       << "  points    : " << msg.points_size();
    for (int i = 0; i < msg.points_size(); ++i) {
        const auto& p = msg.points(i);
        os << "\n    #" << i << "  (" << p.x() << ", " << p.y() << ")";
    }
    Log("DECODE", os.str());

    // Вбудоване текстове представлення від самого protobuf
    Log("DEBUG", "ShortDebugString: " + msg.ShortDebugString());
}

// ---------- main ----------
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    GOOGLE_PROTOBUF_VERIFY_VERSION;

    RawLine raw{
        "Test polyline",
        {{0.0, 0.0}, {10.5, 4.25}, {20.0, -3.0}, {35.75, 12.0}},
        0xFF8800FFu,
        2.5,
    };

    std::string wire = PackLine(raw);  // функція №1
    ConsumeLine(wire);                 // функція №2

    google::protobuf::ShutdownProtobufLibrary();

    std::cout << "\nPress Enter to exit...";
    std::cin.get();
    return 0;
}
