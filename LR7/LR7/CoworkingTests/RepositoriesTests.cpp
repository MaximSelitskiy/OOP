//#include "gtest/gtest.h"
//#include <memory>
//
//// Подключаем модели (предполагается, что они лежат в папке models)
//#include "models/Booking.h"
//#include "models/User.h"
//#include "models/Zone.h"
//
//// Подключаем тестируемые репозитории
//#include "clients/InMemBookingRepository.h"
//#include "clients/InMemUserRepository.h"
//#include "clients/InMemZoneRepository.h"
//
//using namespace Coworking::Clients;
//using namespace Coworking::Models;
//
//// ==============================================================
//// 1. Тесты для InMemBookingRepository
//// Уникальное имя набора тестов: BookingRepoTestSuite
//// ==============================================================
//
//TEST(BookingRepoTestSuite, CheckInitialZonesExist) {
//    InMemBookingRepository repo;
//
//    // В конструкторе создаются зоны с ID 1, 2, 3
//    auto zone1 = repo.GetZoneById(1);
//    ASSERT_TRUE(zone1.has_value());
//    EXPECT_EQ(zone1->name, "Open Space Place A");
//
//    // Зона с ID 99 не должна существовать
//    auto zone99 = repo.GetZoneById(99);
//    EXPECT_FALSE(zone99.has_value());
//}
//
//TEST(BookingRepoTestSuite, SaveAndRetrieveBookingsByZoneId) {
//    InMemBookingRepository repo;
//
//    // Явное заполнение полей для защиты от ошибок порядка в структуре
//    Booking b1;
//    b1.id = 101;
//    b1.userId = 10;
//    b1.zoneId = 2; // Привязываем к зоне 2
//    b1.startTimeEpoch = 1000;
//    b1.endTimeEpoch = 2000;
//
//    Booking b2;
//    b2.id = 102;
//    b2.userId = 11;
//    b2.zoneId = 2; // Привязываем к зоне 2
//    b2.startTimeEpoch = 3000;
//    b2.endTimeEpoch = 4000;
//
//    // Сохраняем
//    repo.SaveBooking(b1);
//    repo.SaveBooking(b2);
//
//    // Проверяем первый метод: GetBookingByZone
//    auto bookings = repo.GetBookingByZone(2);
//    EXPECT_EQ(bookings.size(), 2);
//
//    // Проверяем второй (аналогичный) метод: GetByZoneId
//    auto bookingsById = repo.GetByZoneId(2);
//    EXPECT_EQ(bookingsById.size(), 2);
//
//    // Проверяем пустую зону
//    auto emptyZoneBookings = repo.GetBookingByZone(3);
//    EXPECT_TRUE(emptyZoneBookings.empty());
//}
//
//// ==============================================================
//// 2. Тесты для InMemUserRepository
//// Уникальное имя набора тестов: UserRepoTestSuite
//// ==============================================================
//
//TEST(UserRepoTestSuite, CreateUserAndFindItByUsername) {
//    InMemUserRepository repo;
//
//    // Создание пользователя
//    auto createdUser = repo.Create("john_doe", "pass123", "User");
//    EXPECT_EQ(createdUser.username, "john_doe");
//    EXPECT_EQ(createdUser.id, 1); // Первый ID должен быть 1
//
//    // Поиск существующего пользователя
//    auto foundUser = repo.GetByUsername("john_doe");
//    ASSERT_TRUE(foundUser.has_value());
//    EXPECT_EQ(foundUser->passwordHash, "pass123");
//    EXPECT_EQ(foundUser->role, "User");
//}
//
//TEST(UserRepoTestSuite, GetByUsernameReturnsEmptyIfNotFound) {
//    InMemUserRepository repo;
//    repo.Create("admin", "admin_pass", "Admin");
//
//    // Ищем несуществующего пользователя
//    auto missingUser = repo.GetByUsername("ghost");
//    EXPECT_FALSE(missingUser.has_value());
//}
//
//// ==============================================================
//// 3. Тесты для InMemZoneRepository
//// Уникальное имя набора тестов: ZoneRepoTestSuite
//// ==============================================================
//
//TEST(ZoneRepoTestSuite, InitializesWithDefaultZones) {
//    InMemZoneRepository repo;
//
//    // В конструкторе должно создаться 3 зоны
//    auto allZones = repo.GetAll();
//    EXPECT_EQ(allZones.size(), 3);
//
//    // Проверка первой зоны по умолчанию
//    auto firstZone = repo.GetById(1);
//    ASSERT_TRUE(firstZone.has_value());
//    EXPECT_EQ(firstZone->name, "Open Space Desk A-1");
//}
//
//TEST(ZoneRepoTestSuite, CreateNewZoneAndFindMethods) {
//    InMemZoneRepository repo;
//
//    // Создаем новую зону (ID должен стать 4, так как 3 уже есть)
//    auto newZone = repo.Create("Custom Room X", "Desc", ZoneType::PrivateOffice, 999.0);
//    EXPECT_EQ(newZone.name, "Custom Room X");
//    EXPECT_DOUBLE_EQ(newZone.baseHourlyRate, 999.0);
//
//    // Проверяем поиск по имени
//    auto foundByName = repo.GetByName("Custom Room X");
//    ASSERT_TRUE(foundByName.has_value());
//    EXPECT_EQ(foundByName->id, newZone.id);
//
//    // Проверяем поиск по ID
//    auto foundById = repo.GetById(newZone.id);
//    ASSERT_TRUE(foundById.has_value());
//    EXPECT_EQ(foundById->name, "Custom Room X");
//}
//
//TEST(ZoneRepoTestSuite, FindMethodsReturnEmptyIfNotFound) {
//    InMemZoneRepository repo;
//
//    auto missingById = repo.GetById(999);
//    EXPECT_FALSE(missingById.has_value());
//
//    auto missingByName = repo.GetByName("NonExistent Zone");
//    EXPECT_FALSE(missingByName.has_value());
//}
//TEST(BookingRepoTestSuite, EmptyRepositoryScenario) {
//    InMemBookingRepository emptyRepo;
//    // Удалим зоны из конструктора (если бы могли) или просто ищем по несуществующему ID
//    EXPECT_TRUE(emptyRepo.GetBookingByZone(9999).empty());
//    EXPECT_FALSE(emptyRepo.GetZoneById(9999).has_value());
//}
//TEST(BookingRepoTestSuite, CheckZoneNotFound) {
//    InMemBookingRepository repo;
//    auto result = repo.GetZoneById(9999); // Это заставит код пройти через весь цикл до строки 7
//    EXPECT_FALSE(result.has_value());
//}
//TEST(UserRepoTestSuite, GetByUsername_NullCase) {
//    InMemUserRepository repo;
//    // Вызов метода, когда пользователей вообще нет
//    auto result = repo.GetByUsername("nobody");
//    EXPECT_FALSE(result.has_value());
//}
//
//TEST(ZoneRepoTestSuite, GetAll_WhenNoZones) {
//    InMemZoneRepository repo;
//    // Хотя конструктор заполняет зоны, проверим логику GetAll
//    auto zones = repo.GetAll();
//    EXPECT_FALSE(zones.empty());
//}
//TEST(BookingRepoTestSuite, GetZoneById_NegativeTest) {
//    InMemBookingRepository repo;
//
//    // ЭТОТ тест заставит код пройти весь цикл и попасть в ветку return std::nullopt
//    auto result = repo.GetZoneById(9999);
//
//    // Проверяем, что вернулся именно пустой результат
//    EXPECT_FALSE(result.has_value());
//}