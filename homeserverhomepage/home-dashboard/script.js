/**
 * Homelab Dashboard — Main script
 * Edit CONFIG, SERVICES, and SYSTEM_INFO below to customize your dashboard.
 */

/* ==========================================================================
   CONFIG — Change dashboard branding and footer text here
   ========================================================================== */
const CONFIG = {
  title: "Homelab",
  domain: "home.mydomain.local",
  subtitle: "Self-hosted services dashboard",
  logo: "⬡", // emoji or replace brand logo in HTML with an image
  footer: {
    hostname: "ubuntu-server",
    customText: "Built with ♥ on Ubuntu · LAN only",
  },
};

/* ==========================================================================
   SYSTEM INFO — Mock data for widgets (replace with API fetch later)
   ========================================================================== */
const SYSTEM_INFO = {
  hostname: "ubuntu-server",
  uptime: "12 days, 4h",
  cpu: "18%",
  ram: "42%",
  disk: "71%",
  docker: "14 containers",
  // current time is rendered live in renderSystemWidgets()
};

/**
 * Future API integration example:
 *
 * async function fetchSystemInfo() {
 *   const res = await fetch('/api/system');
 *   if (!res.ok) throw new Error('System API unavailable');
 *   return res.json();
 * }
 */

/* ==========================================================================
   SERVICES — Add, edit, or remove entries here
   ========================================================================== */
const SERVICES = [
  {
    id: "jellyfin",
    name: "Jellyfin",
    description: "Media streaming server for movies, TV, and music",
    url: "https://jellyfin.mydomain.local",
    icon: "🎬",
    category: "Media",
    status: "online",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "nextcloud",
    name: "Nextcloud",
    description: "Personal cloud storage, calendar, and file sync",
    url: "https://cloud.mydomain.local",
    icon: "☁️",
    category: "Storage",
    status: "online",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "immich",
    name: "Immich",
    description: "Self-hosted photo and video backup",
    url: "https://photos.mydomain.local",
    icon: "📷",
    category: "Storage",
    status: "online",
    tags: ["Docker"],
    newTab: true,
  },
  {
    id: "pihole",
    name: "Pi-hole",
    description: "Network-wide ad blocking and DNS",
    url: "http://192.168.1.10/admin",
    icon: "🛡️",
    category: "Networking",
    status: "online",
    tags: ["LAN", "Docker"],
    newTab: true,
  },
  {
    id: "portainer",
    name: "Portainer",
    description: "Docker container management UI",
    url: "https://portainer.mydomain.local",
    icon: "🐳",
    category: "Utilities",
    status: "online",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "homeassistant",
    name: "Home Assistant",
    description: "Smart home automation and device control",
    url: "https://ha.mydomain.local",
    icon: "🏠",
    category: "Smart Home",
    status: "online",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "qbittorrent",
    name: "qBittorrent",
    description: "BitTorrent download client with web UI",
    url: "https://qbit.mydomain.local",
    icon: "⬇️",
    category: "Utilities",
    status: "maintenance",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "grafana",
    name: "Grafana",
    description: "Metrics dashboards and monitoring visualization",
    url: "https://grafana.mydomain.local",
    icon: "📊",
    category: "Monitoring",
    status: "online",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "sonarr",
    name: "Sonarr",
    description: "TV series download and library management",
    url: "https://sonarr.mydomain.local",
    icon: "📺",
    category: "Media",
    status: "online",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "radarr",
    name: "Radarr",
    description: "Movie download and library management",
    url: "https://radarr.mydomain.local",
    icon: "🎞️",
    category: "Media",
    status: "online",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "proxmox",
    name: "Proxmox",
    description: "Virtualization and LXC container hypervisor",
    url: "https://192.168.1.5:8006",
    icon: "🖥️",
    category: "Utilities",
    status: "online",
    tags: ["VM", "LAN"],
    newTab: true,
  },
  {
    id: "gitea",
    name: "Gitea",
    description: "Self-hosted Git server and code hosting",
    url: "https://git.mydomain.local",
    icon: "🔀",
    category: "Development",
    status: "online",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "filebrowser",
    name: "File Browser",
    description: "Web-based file manager for the server",
    url: "https://files.mydomain.local",
    icon: "📁",
    category: "Storage",
    status: "online",
    tags: ["Docker"],
    newTab: true,
  },
  {
    id: "minecraft",
    name: "Minecraft Panel",
    description: "Game server control panel for Minecraft",
    url: "https://mc.mydomain.local",
    icon: "⛏️",
    category: "Games",
    status: "unknown",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "wireguard",
    name: "WireGuard VPN",
    description: "VPN admin and peer configuration",
    url: "https://vpn.mydomain.local",
    icon: "🔐",
    category: "Networking",
    status: "online",
    tags: ["Docker", "Reverse Proxy"],
    newTab: true,
  },
  {
    id: "router",
    name: "Router Admin",
    description: "Network gateway and firewall settings",
    url: "http://192.168.1.1",
    icon: "🌐",
    category: "Networking",
    status: "online",
    tags: ["LAN"],
    newTab: false,
  },
];

/* ==========================================================================
   Categories derived from services (add custom ones if needed)
   ========================================================================== */
const CATEGORIES = [
  "All",
  "Media",
  "Storage",
  "Networking",
  "Monitoring",
  "Development",
  "Smart Home",
  "Utilities",
  "Games",
];

/* ==========================================================================
   State & localStorage keys
   ========================================================================== */
const STORAGE_KEYS = {
  theme: "homelab-theme",
  favorites: "homelab-favorites",
  sort: "homelab-sort",
  category: "homelab-category",
};

const state = {
  searchQuery: "",
  activeCategory: "All",
  sortBy: "default",
  favorites: new Set(),
};

/* ==========================================================================
   DOM references
   ========================================================================== */
const elements = {
  themeToggle: document.getElementById("themeToggle"),
  dashboardTitle: document.getElementById("dashboardTitle"),
  dashboardDomain: document.getElementById("dashboardDomain"),
  dashboardSubtitle: document.getElementById("dashboardSubtitle"),
  brandLogo: document.getElementById("brandLogo"),
  systemWidgets: document.getElementById("systemWidgets"),
  categoryFilters: document.getElementById("categoryFilters"),
  serviceSearch: document.getElementById("serviceSearch"),
  searchClear: document.getElementById("searchClear"),
  sortSelect: document.getElementById("sortSelect"),
  servicesGrid: document.getElementById("servicesGrid"),
  servicesMeta: document.getElementById("servicesMeta"),
  emptyState: document.getElementById("emptyState"),
  footerHostname: document.getElementById("footerHostname"),
  footerUpdated: document.getElementById("footerUpdated"),
  footerCustom: document.getElementById("footerCustom"),
};

/* ==========================================================================
   Initialization
   ========================================================================== */
function init() {
  applyConfig();
  loadPreferences();
  initTheme();
  renderSystemWidgets();
  renderCategoryFilters();
  renderServices();
  bindEvents();
  updateFooterTimestamp();
  startClock();

  // Optional: poll system info from API
  // refreshSystemInfo();
}

function applyConfig() {
  elements.dashboardTitle.textContent = CONFIG.title;
  elements.dashboardDomain.textContent = CONFIG.domain;
  elements.dashboardSubtitle.textContent = CONFIG.subtitle;
  elements.brandLogo.textContent = CONFIG.logo;
  elements.footerHostname.textContent = `Host: ${CONFIG.footer.hostname}`;
  elements.footerCustom.textContent = CONFIG.footer.customText;
  document.title = `${CONFIG.title} — ${CONFIG.domain}`;
}

function loadPreferences() {
  const savedFavorites = localStorage.getItem(STORAGE_KEYS.favorites);
  if (savedFavorites) {
    try {
      state.favorites = new Set(JSON.parse(savedFavorites));
    } catch {
      state.favorites = new Set();
    }
  }

  const savedSort = localStorage.getItem(STORAGE_KEYS.sort);
  if (savedSort) {
    state.sortBy = savedSort;
    elements.sortSelect.value = savedSort;
  }

  const savedCategory = localStorage.getItem(STORAGE_KEYS.category);
  if (savedCategory && CATEGORIES.includes(savedCategory)) {
    state.activeCategory = savedCategory;
  }
}

function saveFavorites() {
  localStorage.setItem(
    STORAGE_KEYS.favorites,
    JSON.stringify([...state.favorites])
  );
}

/* ==========================================================================
   Theme
   ========================================================================== */
function initTheme() {
  const saved = localStorage.getItem(STORAGE_KEYS.theme);
  const prefersDark = window.matchMedia("(prefers-color-scheme: dark)").matches;
  const theme = saved || (prefersDark ? "dark" : "light");
  setTheme(theme);
}

function setTheme(theme) {
  document.documentElement.setAttribute("data-theme", theme);
  localStorage.setItem(STORAGE_KEYS.theme, theme);
}

function toggleTheme() {
  const current = document.documentElement.getAttribute("data-theme");
  setTheme(current === "dark" ? "light" : "dark");
}

/* ==========================================================================
   System widgets
   ========================================================================== */
function renderSystemWidgets() {
  const now = new Date();
  const timeStr = now.toLocaleString(undefined, {
    weekday: "short",
    month: "short",
    day: "numeric",
    hour: "2-digit",
    minute: "2-digit",
  });

  const widgets = [
    { label: "Hostname", value: SYSTEM_INFO.hostname, className: "widget-value--accent" },
    { label: "Uptime", value: SYSTEM_INFO.uptime },
    { label: "CPU", value: SYSTEM_INFO.cpu, className: "widget-value--success" },
    { label: "RAM", value: SYSTEM_INFO.ram, className: "widget-value--success" },
    { label: "Disk", value: SYSTEM_INFO.disk, className: "widget-value--warning" },
    { label: "Docker", value: SYSTEM_INFO.docker },
    { label: "Local Time", value: timeStr, id: "widgetClock" },
  ];

  elements.systemWidgets.innerHTML = widgets
    .map(
      (w) => `
        <div class="widget">
          <span class="widget-label">${escapeHtml(w.label)}</span>
          <span class="widget-value ${w.className || ""}" ${w.id ? `id="${w.id}"` : ""}>${escapeHtml(w.value)}</span>
        </div>
      `
    )
    .join("");
}

function startClock() {
  setInterval(() => {
    const clock = document.getElementById("widgetClock");
    if (!clock) return;
    clock.textContent = new Date().toLocaleString(undefined, {
      weekday: "short",
      month: "short",
      day: "numeric",
      hour: "2-digit",
      minute: "2-digit",
      second: "2-digit",
    });
  }, 1000);
}

/**
 * Future: replace mock SYSTEM_INFO with live data
 *
 * async function refreshSystemInfo() {
 *   try {
 *     const data = await fetchSystemInfo();
 *     Object.assign(SYSTEM_INFO, data);
 *     renderSystemWidgets();
 *   } catch (err) {
 *     console.warn('System info unavailable:', err);
 *   }
 * }
 */

/* ==========================================================================
   Category filters
   ========================================================================== */
function renderCategoryFilters() {
  elements.categoryFilters.innerHTML = CATEGORIES.map(
    (cat) => `
      <button
        type="button"
        class="filter-btn${cat === state.activeCategory ? " active" : ""}"
        data-category="${escapeHtml(cat)}"
        role="tab"
        aria-selected="${cat === state.activeCategory}"
      >${escapeHtml(cat)}</button>
    `
  ).join("");
}

function setActiveCategory(category) {
  state.activeCategory = category;
  localStorage.setItem(STORAGE_KEYS.category, category);
  renderCategoryFilters();
  renderServices();
}

/* ==========================================================================
   Service filtering, sorting, rendering
   ========================================================================== */
function getFilteredServices() {
  const query = state.searchQuery.trim().toLowerCase();

  let filtered = SERVICES.filter((service) => {
    const matchesCategory =
      state.activeCategory === "All" || service.category === state.activeCategory;

    const matchesSearch =
      !query ||
      service.name.toLowerCase().includes(query) ||
      service.description.toLowerCase().includes(query) ||
      service.category.toLowerCase().includes(query) ||
      (service.tags && service.tags.some((t) => t.toLowerCase().includes(query)));

    return matchesCategory && matchesSearch;
  });

  filtered = sortServices(filtered);
  return filtered;
}

function sortServices(list) {
  const items = [...list];

  switch (state.sortBy) {
    case "name":
      items.sort((a, b) => a.name.localeCompare(b.name));
      break;
    case "category":
      items.sort((a, b) => {
        const cat = a.category.localeCompare(b.category);
        return cat !== 0 ? cat : a.name.localeCompare(b.name);
      });
      break;
    case "status": {
      const order = { online: 0, maintenance: 1, unknown: 2, offline: 3 };
      items.sort((a, b) => {
        const diff = (order[a.status] ?? 4) - (order[b.status] ?? 4);
        return diff !== 0 ? diff : a.name.localeCompare(b.name);
      });
      break;
    }
    case "favorites":
      items.sort((a, b) => {
        const aFav = state.favorites.has(a.id) ? 0 : 1;
        const bFav = state.favorites.has(b.id) ? 0 : 1;
        return aFav - bFav || a.name.localeCompare(b.name);
      });
      break;
    default:
      break;
  }

  return items;
}

function renderServices() {
  const services = getFilteredServices();
  elements.servicesGrid.innerHTML = services
    .map((service, index) => renderServiceCard(service, index))
    .join("");

  const total = SERVICES.length;
  const shown = services.length;
  elements.servicesMeta.textContent =
    shown === total
      ? `${total} service${total !== 1 ? "s" : ""}`
      : `${shown} of ${total} shown`;

  elements.emptyState.hidden = shown > 0;
}

function renderServiceCard(service, index) {
  const isFavorite = state.favorites.has(service.id);
  const status = service.status || "unknown";
  const tags = service.tags || [];
  const newTab = service.newTab !== false;
  const rel = newTab ? ' rel="noopener noreferrer"' : "";
  const target = newTab ? ' target="_blank"' : "";

  return `
    <article
      class="service-card${isFavorite ? " is-favorite" : ""}"
      role="listitem"
      data-service-id="${escapeHtml(service.id)}"
      style="animation-delay: ${Math.min(index * 0.04, 0.4)}s"
    >
      <a
        href="${escapeHtml(service.url)}"
        class="card-link-overlay"
        aria-label="Open ${escapeHtml(service.name)}"
        ${target}${rel}
      ></a>

      <div class="card-actions">
        <button
          type="button"
          class="card-action-btn${isFavorite ? " is-favorite" : ""}"
          data-action="favorite"
          data-id="${escapeHtml(service.id)}"
          aria-label="${isFavorite ? "Remove from favorites" : "Add to favorites"}"
          title="${isFavorite ? "Unpin" : "Pin favorite"}"
        >${isFavorite ? "★" : "☆"}</button>
        <button
          type="button"
          class="card-action-btn"
          data-action="copy"
          data-url="${escapeHtml(service.url)}"
          aria-label="Copy URL for ${escapeHtml(service.name)}"
          title="Copy URL"
        >⎘</button>
        <button
          type="button"
          class="card-action-btn"
          data-action="open"
          data-url="${escapeHtml(service.url)}"
          data-new-tab="${newTab}"
          aria-label="Open ${escapeHtml(service.name)} in ${newTab ? "new tab" : "same tab"}"
          title="Open"
        >↗</button>
      </div>

      <div class="service-card-header">
        <div class="service-icon" aria-hidden="true">${service.icon || "🔗"}</div>
        <div class="service-info">
          <div class="service-name-row">
            <h3 class="service-name">${escapeHtml(service.name)}</h3>
          </div>
          <p class="service-description">${escapeHtml(service.description)}</p>
        </div>
      </div>

      <div class="service-card-footer">
        <span class="status-pill status-pill--${escapeHtml(status)}">
          <span class="status-dot" aria-hidden="true"></span>
          ${escapeHtml(status)}
        </span>
        <span class="badge badge--category" data-category="${escapeHtml(service.category)}">${escapeHtml(service.category)}</span>
        ${tags.map((tag) => `<span class="badge badge--tag">${escapeHtml(tag)}</span>`).join("")}
      </div>
    </article>
  `;
}

/**
 * Future: health check integration
 *
 * async function checkServiceHealth(service) {
 *   try {
 *     const res = await fetch(`/api/health?url=${encodeURIComponent(service.url)}`);
 *     const { status } = await res.json();
 *     return status; // 'online' | 'offline' | ...
 *   } catch {
 *     return 'unknown';
 *   }
 * }
 */

/* ==========================================================================
   Event handlers
   ========================================================================== */
function bindEvents() {
  elements.themeToggle.addEventListener("click", toggleTheme);

  elements.serviceSearch.addEventListener("input", (e) => {
    state.searchQuery = e.target.value;
    elements.searchClear.hidden = !state.searchQuery;
    renderServices();
  });

  elements.searchClear.addEventListener("click", () => {
    state.searchQuery = "";
    elements.serviceSearch.value = "";
    elements.searchClear.hidden = true;
    elements.serviceSearch.focus();
    renderServices();
  });

  elements.sortSelect.addEventListener("change", (e) => {
    state.sortBy = e.target.value;
    localStorage.setItem(STORAGE_KEYS.sort, state.sortBy);
    renderServices();
  });

  elements.categoryFilters.addEventListener("click", (e) => {
    const btn = e.target.closest(".filter-btn");
    if (!btn) return;
    setActiveCategory(btn.dataset.category);
  });

  elements.servicesGrid.addEventListener("click", (e) => {
    const btn = e.target.closest(".card-action-btn");
    if (!btn) return;

    e.preventDefault();
    e.stopPropagation();

    const action = btn.dataset.action;

    if (action === "favorite") {
      toggleFavorite(btn.dataset.id);
      return;
    }

    if (action === "copy") {
      copyToClipboard(btn.dataset.url);
      return;
    }

    if (action === "open") {
      const url = btn.dataset.url;
      const newTab = btn.dataset.newTab === "true";
      if (newTab) {
        window.open(url, "_blank", "noopener,noreferrer");
      } else {
        window.location.href = url;
      }
    }
  });
}

function toggleFavorite(serviceId) {
  if (state.favorites.has(serviceId)) {
    state.favorites.delete(serviceId);
  } else {
    state.favorites.add(serviceId);
  }
  saveFavorites();
  renderServices();
}

async function copyToClipboard(text) {
  try {
    await navigator.clipboard.writeText(text);
    showToast("URL copied to clipboard");
  } catch {
    showToast("Could not copy URL");
  }
}

function showToast(message) {
  let toast = document.querySelector(".toast");
  if (!toast) {
    toast = document.createElement("div");
    toast.className = "toast";
    toast.setAttribute("role", "status");
    toast.setAttribute("aria-live", "polite");
    document.body.appendChild(toast);
  }

  toast.textContent = message;
  toast.classList.add("is-visible");

  clearTimeout(showToast._timer);
  showToast._timer = setTimeout(() => {
    toast.classList.remove("is-visible");
  }, 2200);
}

function updateFooterTimestamp() {
  const now = new Date();
  elements.footerUpdated.textContent = `Last updated: ${now.toLocaleDateString(undefined, {
    year: "numeric",
    month: "short",
    day: "numeric",
  })}`;
}

/* ==========================================================================
   Utilities
   ========================================================================== */
function escapeHtml(str) {
  if (str == null) return "";
  return String(str)
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;")
    .replace(/'/g, "&#39;");
}

/* ==========================================================================
   Boot
   ========================================================================== */
document.addEventListener("DOMContentLoaded", init);
