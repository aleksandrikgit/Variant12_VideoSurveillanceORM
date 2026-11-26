
#include "CameraRepository.h"
#include "RawSQLite.h"
#include "EventState.h"
#include "Strategy.h"
#include "Observer.h"
#include "Factory.h"

#include <iostream>
#include <iomanip>
#include <filesystem>
#include <vector>
#include <string>

using namespace sqlite_orm;

static void seedData(Storage& storage) {
    storage.remove_all<Event>();
    storage.remove_all<Camera>();

    std::vector<Camera> cameras = {
        {0, "Cam-Entrance", "Main entrance", "192.168.1.10", "active"},
        {0, "Cam-Parking", "Parking lot", "192.168.1.11", "active"},
        {0, "Cam-Hall", "Main hall", "192.168.1.12", "active"},
        {0, "Cam-Warehouse", "Warehouse", "192.168.1.13", "maintenance"},
        {0, "Cam-Office", "Office", "192.168.1.14", "active"}
    };

    std::vector<int> ids;
    for (const auto& camera : cameras) {
        ids.push_back(static_cast<int>(storage.insert(camera)));
    }

    const std::vector<Event> events = {
        {0, ids[0], "Motion", "2026-11-01 08:10:00", "Movement near entrance", 0.91},
        {0, ids[0], "Person", "2026-11-01 09:20:00", "Person detected", 0.96},
        {0, ids[0], "Motion", "2026-11-02 10:15:00", "Movement near door", 0.83},
        {0, ids[1], "Vehicle", "2026-11-02 11:00:00", "Vehicle entered parking", 0.94},
        {0, ids[1], "Person", "2026-11-02 11:30:00", "Person near vehicle", 0.88},
        {0, ids[1], "Motion", "2026-11-03 07:45:00", "Movement in parking", 0.79},
        {0, ids[2], "Person", "2026-11-03 12:00:00", "Person in hall", 0.97},
        {0, ids[2], "Motion", "2026-11-03 12:30:00", "Movement in hall", 0.86},
        {0, ids[2], "Unknown", "2026-11-04 01:10:00", "Unclassified object", 0.62},
        {0, ids[3], "Motion", "2026-11-04 14:00:00", "Movement in warehouse", 0.90},
        {0, ids[3], "Person", "2026-11-04 14:20:00", "Worker detected", 0.98},
        {0, ids[3], "Fire", "2026-11-05 02:00:00", "Possible smoke detected", 0.72},
        {0, ids[4], "Person", "2026-11-05 08:00:00", "Employee entered office", 0.95},
        {0, ids[4], "Motion", "2026-11-05 08:30:00", "Movement in office", 0.81},
        {0, ids[4], "Unknown", "2026-11-05 22:10:00", "Unknown activity", 0.58}
    };

    for (const auto& event : events) {
        storage.insert(event);
    }
}

static void runQueries(Storage& storage) {
    std::cout << "\n=== FILTER: Person events ===\n";

    auto personEvents = storage.get_all<Event>(
        where(c(&Event::eventType) == "Person"),
        order_by(&Event::eventTime)
    );

    for (const auto& e : personEvents) {
        std::cout << e.id << " | camera " << e.cameraId << " | "
                  << e.eventTime << " | confidence " << e.confidence << '\n';
    }

    std::cout << "\n=== SORT + LIMIT: latest 5 events ===\n";

    auto latest = storage.get_all<Event>(
        order_by(&Event::eventTime).desc(), limit(5)
    );

    for (const auto& e : latest) {
        std::cout << e.eventTime << " | " << e.eventType
                  << " | " << e.description << '\n';
    }

    std::cout << "\n=== AGGREGATES ===\n";
    std::cout << "Events count: " << storage.count<Event>() << '\n';

    auto averageConfidence = storage.avg(&Event::confidence);
    std::cout << "Average confidence: " << averageConfidence << '\n';

    std::cout << "\n=== GROUP BY camera ===\n";

    auto grouped = storage.select(
        columns(&Event::cameraId, count(&Event::id), avg(&Event::confidence)),
        group_by(&Event::cameraId)
    );

    for (const auto& [cameraId, amount, avgConfidence] : grouped) {
        std::cout << "Camera ID: " << cameraId
                  << " | events: " << amount
                  << " | avg confidence: " << avgConfidence << '\n';
    }

    std::cout << "\n=== INNER JOIN Camera + Event ===\n";

    auto joined = storage.select(
        columns(&Camera::name, &Event::eventType, &Event::eventTime,
                &Event::description, &Event::confidence),
        inner_join<Event>(on(c(&Camera::id) == &Event::cameraId)),
        order_by(&Event::eventTime)
    );

    for (const auto& [cameraName, type, time, description, confidence] : joined) {
        std::cout << cameraName << " | " << type << " | " << time
                  << " | " << description << " | " << confidence << '\n';
    }
}

static void runTransactions(Storage& storage) {
    std::cout << "\n=== TRANSACTION COMMIT ===\n";

    const auto before = storage.count<Camera>();

    bool committed = storage.transaction([&] {
        Camera camera{0, "Cam-New", "Emergency exit", "192.168.1.99", "active"};
        int cameraId = static_cast<int>(storage.insert(camera));

        Event event{0, cameraId, "Motion", "2026-11-11 15:00:00",
                    "Initial event after camera registration", 0.93};

        storage.insert(event);
        return true;
    });

    std::cout << "Committed: " << std::boolalpha << committed
              << " | cameras before: " << before
              << " | cameras after: " << storage.count<Camera>()
              << " | events after: " << storage.count<Event>() << '\n';

    std::cout << "\n=== TRANSACTION ROLLBACK (invalid foreign key) ===\n";

    const auto camerasBefore = storage.count<Camera>();
    const auto eventsBefore = storage.count<Event>();

    try {
        storage.transaction([&] {
            Camera camera{0, "Cam-Rollback-Test", "Test location",
                          "192.168.1.250", "active"};

            storage.insert(camera);

            Event invalid{0, -999, "Motion", "2026-11-11 15:10:00",
                          "Invalid camera reference", 0.50};

            storage.insert(invalid);
            return true;
        });
    }
    catch (const std::exception& ex) {
        std::cout << "Expected error: " << ex.what() << '\n';
    }

    const auto camerasAfter = storage.count<Camera>();
    const auto eventsAfter = storage.count<Event>();

    auto rollbackCamera = storage.get_all<Camera>(
        where(c(&Camera::name) == "Cam-Rollback-Test")
    );

    std::cout << "Cameras before/after: " << camerasBefore << " / " << camerasAfter << '\n'
              << "Events before/after: " << eventsBefore << " / " << eventsAfter << '\n'
              << "Rollback camera exists: " << std::boolalpha
              << !rollbackCamera.empty() << " (must be false)\n";
}

static void runWithoutTransaction(Storage& storage) {
    std::cout << "\n=== RELATED OPERATIONS WITHOUT EXPLICIT TRANSACTION ===\n";

    const auto camerasBefore = storage.count<Camera>();
    const auto eventsBefore = storage.count<Event>();

    int createdId = -1;

    try {
        Camera camera{0, "Cam-Without-Tx", "Temporary test area",
                      "192.168.1.251", "active"};

        createdId = static_cast<int>(storage.insert(camera));

        std::cout << "First operation succeeded; camera ID: "
                  << createdId << '\n';

        Event invalid{0, -999, "Motion", "2026-11-11 15:20:00",
                      "Invalid event without transaction", 0.40};

        storage.insert(invalid);
    }
    catch (const std::exception& ex) {
        std::cout << "Second operation failed: " << ex.what() << '\n';
    }

    const auto camerasAfter = storage.count<Camera>();
    const auto eventsAfter = storage.count<Event>();

    std::cout << "Cameras before/after: " << camerasBefore << " / " << camerasAfter << '\n'
              << "Events before/after: " << eventsBefore << " / " << eventsAfter << '\n'
              << "The first insert remains in the database because there was no transaction.\n";

    if (createdId >= 0) {
        storage.remove<Camera>(createdId);
    }
}

static void runRepositoryDemo() {
    std::cout << "\n=== REPOSITORY CRUD ===\n";

    SQLiteCameraRepository concrete("video_surveillance.db");
    ICameraRepository& repository = concrete;

    Camera camera{0, "Cam-Repository-Test", "Server room",
                  "192.168.1.77", "active"};

    int id = repository.add(camera);
    std::cout << "Created camera ID: " << id << '\n';

    auto found = repository.findById(id);

    if (found) {
        std::cout << "Found: " << found->name
                  << " | " << found->location << '\n';

        found->status = "maintenance";
        repository.update(*found);
    }

    std::cout << "Updated status: "
              << repository.findById(id)->status << '\n';

    std::cout << "Camera count through Repository: "
              << repository.findAll().size() << '\n';

    repository.remove(id);

    std::cout << "Exists after delete: " << std::boolalpha
              << repository.findById(id).has_value() << '\n';
}

// Р”РµРјРѕРЅСЃС‚СЂР°С†С–СЏ РїР°С‚РµСЂРЅСѓ State
static void runStateDemo() {
    std::cout << "\n=== STATE DESIGN PATTERN ===\n";

    EventContext event;

    std::cout << "Initial state: "
              << event.currentState() << '\n';

    event.verify();

    std::cout << "After verification: "
              << event.currentState() << '\n';

    event.process();

    std::cout << "After processing: "
              << event.currentState() << '\n';

    EventContext rejectedEvent;

    std::cout << "Second event initial state: "
              << rejectedEvent.currentState() << '\n';

    rejectedEvent.reject();

    std::cout << "After rejection: "
              << rejectedEvent.currentState() << '\n';

    std::cout << "State demonstration completed successfully.\n";
}


// Демонстрація патерну Strategy
static void runStrategyDemo() {
    std::cout << "\n=== STRATEGY DESIGN PATTERN ===\n";

    PriorityParameters parameters{
        0.9,  // Важливість події
        0.7,  // Тривалість події
        0.5   // Час очікування
    };

    PriorityCalculator calculator(
        std::make_unique<MaximumPriorityStrategy>()
    );

    std::cout << calculator.strategyName()
              << " | Priority: "
              << calculator.calculate(parameters) << '\n';

    calculator.setStrategy(
        std::make_unique<WeightedSumStrategy>()
    );

    std::cout << calculator.strategyName()
              << " | Priority: "
              << calculator.calculate(parameters) << '\n';

    calculator.setStrategy(
        std::make_unique<NormalizedWeightedStrategy>()
    );

    std::cout << calculator.strategyName()
              << " | Priority: "
              << calculator.calculate(parameters) << '\n';

    std::cout << "Strategy demonstration completed successfully.\n";
}


// Демонстрація патерну Observer
static void runObserverDemo() {
    std::cout << "\n=== OBSERVER DESIGN PATTERN ===\n";

    EventNotifier notifier;

    auto console = std::make_shared<ConsoleObserver>();
    auto security = std::make_shared<SecurityObserver>();
    auto logging = std::make_shared<LoggingObserver>();

    notifier.subscribe(console);
    notifier.subscribe(security);
    notifier.subscribe(logging);

    std::cout << "\n--- Notification 1: Motion ---\n";
    notifier.notify(
        "Motion",
        "Movement detected near the main entrance"
    );

    std::cout << "\n--- Notification 2: Fire ---\n";
    notifier.notify(
        "Fire",
        "Possible fire detected in the warehouse"
    );

    std::cout << "\n--- Unsubscribe ConsoleObserver ---\n";
    notifier.unsubscribe(console);

    std::cout << "\n--- Notification 3: Intrusion ---\n";
    notifier.notify(
        "Intrusion",
        "Unauthorized access detected"
    );

    std::cout << "\nObserver demonstration completed successfully.\n";
}


// Демонстрація патерну Factory Method
static void runFactoryDemo() {
    std::cout << "\n=== FACTORY METHOD DESIGN PATTERN ===\n";

    MotionEventFactory motionFactory;
    PersonEventFactory personFactory;
    FireEventFactory fireFactory;

    std::vector<const EventFactory*> factories = {
        &motionFactory,
        &personFactory,
        &fireFactory
    };

    for (const auto* factory : factories) {
        auto event = factory->createEvent();
        event->display();
    }

    std::cout << "Factory Method demonstration completed successfully.\n";
}

int main() {
    try {
        runRawSQLiteDemo();
        runRepositoryDemo();

        auto storage = createStorage("video_surveillance.db");
        storage.sync_schema();

        seedData(storage);

        std::cout << "\n=== DATABASE INITIALIZED ===\n"
                  << "Cameras: " << storage.count<Camera>() << '\n'
                  << "Events: " << storage.count<Event>() << '\n';

        runQueries(storage);
        runTransactions(storage);
        runWithoutTransaction(storage);

        // Р’РёРєР»РёРє РїР°С‚РµСЂРЅСѓ State
        runStateDemo();
        runStrategyDemo();
        runObserverDemo();
        runFactoryDemo();

        std::cout << "\nAll demonstrations completed successfully.\n";
    }
    catch (const std::exception& ex) {
        std::cerr << "Application error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}



