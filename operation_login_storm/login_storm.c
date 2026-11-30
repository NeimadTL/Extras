#include <stdio.h>
#include <string.h>

#define MAX_EVENTS 8
#define MAX_FAILED_ATTEMPT 3
#define REGISTER_ERROR -1
#define REGISTER_OK 0
#define REGISTER_BLOCKED 1
#define IP_BLOCKED 1
#define IP_NOT_BLOCKED 0

typedef struct {
    char ip[16];
    char username[32];
    int authenticated;
} LoginEvent;

typedef struct {
    char ip[16];
    int failed_attempts;
    int blocked;
} FailedLoginEvent;

int blocked_ip(const char *ip, const FailedLoginEvent ips_list[], int used_entries){
  if (ip == NULL || ips_list == NULL || !(used_entries >= 0 && used_entries <= MAX_EVENTS)) {
      return REGISTER_ERROR;
  }

  for (int i = 0; i < used_entries; i++) {
     if (strcmp(ip, ips_list[i].ip) == 0 && ips_list[i].blocked == 1) { return IP_BLOCKED; };
  }

  return IP_NOT_BLOCKED;
}

int register_failed_attempt(const char *ip, FailedLoginEvent ips_list[], int *used_entries) {
  if (ip == NULL || ips_list == NULL || used_entries == NULL || !(*used_entries >= 0 && *used_entries <= MAX_EVENTS)) {
    return REGISTER_ERROR;
  }

  int known_ip = 0;

  for (int i = 0; i < *used_entries; i++) {
       if (strcmp(ip, ips_list[i].ip) == 0) {
           known_ip = 1;
           ips_list[i].failed_attempts++;

           if (ips_list[i].failed_attempts >= MAX_FAILED_ATTEMPT) {
               ips_list[i].blocked = 1;
               return REGISTER_BLOCKED;
           }

           break;
       }
  } 

  if (!known_ip) {
      
      if (*used_entries >= MAX_EVENTS) {
          return REGISTER_ERROR;
      } 

      FailedLoginEvent e;

      if ((size_t)snprintf(e.ip, sizeof(e.ip), "%s", ip) >= sizeof(e.ip)) {
          return REGISTER_ERROR;
      }

      e.failed_attempts = 1;
      e.blocked = 0;
      ips_list[*used_entries] = e;
      (*used_entries)++;
  }

  return REGISTER_OK;
}

int main(void) {

    LoginEvent events[MAX_EVENTS] = {
        {"192.168.1.50", "admin", 0},
        {"192.168.1.50", "admin", 0},
	{"192.168.1.50", "admin", 0},
	{"192.168.1.20", "alice", 1},
        {"192.168.1.50", "admin", 1},
        {"192.168.1.20", "alice", 1},
        {"192.168.1.50", "root", 0},
        {"192.168.1.20", "alice", 1}
    };

    FailedLoginEvent failed_events[MAX_EVENTS] = { 0 };
    int failed_count = 0;

    printf("=== LOGIN SERVICE STARTED ===\n\n");

    for (int i = 0; i < MAX_EVENTS; i++) {

        printf("[REQUEST] IP: %s | User: %s\n",
               events[i].ip,
               events[i].username);

        int status = blocked_ip(events[i].ip, failed_events, failed_count);
        
        if (status == IP_BLOCKED) {
            printf("[BLOCKED] Authentication blocked\n");
            continue;
        }

        if (status == REGISTER_ERROR) {
            printf("[ERROR] Could not check IP status\n");
            continue;
        }

        if (events[i].authenticated) {
            printf("[SUCCESS] Authentication accepted\n");
        } else {
            printf("[FAILED] Authentication rejected\n");
            
            int result = register_failed_attempt(events[i].ip, failed_events, &failed_count);

            if (result == REGISTER_ERROR) { printf("[ERROR] Could not register failed attempt\n"); }
            if (result == REGISTER_BLOCKED) { printf("[BLOCKED] %s has reached failed attempt limit\n", events[i].ip); }
        }
    }

    return 0;
}

