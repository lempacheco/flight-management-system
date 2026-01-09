#include "../../include/database/reservation_manager.h"

#include "../../include/models/datetime.h"

typedef struct reservationManager{
	GHashTable* reservation_by_reservation_id;
    GHashTable*  total_per_week;  // key:char* week, value: GHashTable (doc->float*)

} ReservationManager;

ReservationManager* create_reservation_manager(void){
    ReservationManager* reservation_manager = malloc(sizeof(struct reservationManager));
    GHashTable* reservation_by_reservation_id = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_reservation
    );

    GHashTable* total_per_week = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify) g_hash_table_destroy
    );

    reservation_manager->reservation_by_reservation_id = reservation_by_reservation_id;
    reservation_manager->total_per_week = total_per_week;

    return reservation_manager;
}

void add_reservation(ReservationManager* reservation_manager, Reservation* reservation){
	char* id = g_strdup(get_reservation_id(reservation));
	g_hash_table_insert(reservation_manager->reservation_by_reservation_id, id, reservation);
}

GHashTable* get_all_reservations_by_id(ReservationManager* reservation_manager){
    return reservation_manager->reservation_by_reservation_id;
}

GHashTable* get_total_per_week (ReservationManager* reservation_manager){
    return reservation_manager->total_per_week;
}

GHashTable* get_week_table (ReservationManager* reservation_manager, const char* week_key){
    return (GHashTable*)g_hash_table_lookup(reservation_manager->total_per_week, week_key);
}

Reservation* get_reservation_by_id(ReservationManager* reservation_manager, char* id){
   return (Reservation*)g_hash_table_lookup(reservation_manager->reservation_by_reservation_id, id);
}

void destroy_reservation_manager(ReservationManager* reservation_manager){
    if (!reservation_manager) return;

    g_hash_table_destroy(reservation_manager->reservation_by_reservation_id);

    if(reservation_manager->total_per_week) g_hash_table_destroy(reservation_manager->total_per_week);

    free(reservation_manager);
}

char* get_week_by_datetime(char departure[]){
  if (departure[0] == '\0') return NULL;

  int year  = get_year(departure);
  int month = get_month(departure);
  int day   = get_day(departure);

  struct tm TM;
  memset(&TM, 0, sizeof(struct tm));

  TM.tm_year = year - 1900;
	TM.tm_mon  = month - 1;
  TM.tm_mday = day;
  TM.tm_hour = 12;

  if (mktime(&TM) == (time_t)-1) {
      return NULL;
  }

  int wday = TM.tm_wday; // 0 = sunday

  TM.tm_mday -= wday;

  if (mktime(&TM) == (time_t)-1) {
    return NULL;
  }

  char *sunday = malloc(20);
  if (!sunday) return NULL;

  snprintf(sunday, 20, "%04d-%02d-%02d",
           TM.tm_year + 1900,
           TM.tm_mon + 1,
           TM.tm_mday);

  return sunday;

}

void update_week(ReservationManager* reservation_manager, const char* doc, float price, char* week_key){
  if (!reservation_manager || !doc || !week_key) return;

  GHashTable* totalPerWeek = get_total_per_week(reservation_manager);
  GHashTable* weekTable = get_week_table(reservation_manager, week_key);

  if(!weekTable){
    weekTable = g_hash_table_new_full(g_str_hash,
                g_str_equal,
                g_free,
                free);
    g_hash_table_insert(totalPerWeek, week_key, weekTable);
  } else free(week_key);

  float* total = g_hash_table_lookup(weekTable, doc);
  if(!total){
    total = malloc(sizeof(float));
    *total = price;
    g_hash_table_insert(weekTable, g_strdup(doc), total);
  } else {
    *total += price;
  }
}
