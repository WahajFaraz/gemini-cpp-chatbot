const DEFAULT_API_KEY = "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";
const DEFAULT_MODEL = "google/gemini-2.0-flash-001";

const chatWindow = document.querySelector("#chat-window");
const chatForm = document.querySelector("#chat-form");
const textarea = document.querySelector("#user-input");
const statusPill = document.querySelector("#status-pill");
const template = document.querySelector("#message-template");
const newChatBtn = document.querySelector("#new-chat");

let history = [];
let isSending = false;

const timestamp = () =>
  new Date().toLocaleTimeString(undefined, {
    hour: "2-digit",
    minute: "2-digit",
  });

const setStatus = (text, busy = false) => {
  statusPill.textContent = text;
  statusPill.classList.toggle("is-busy", busy);
};

const createBubble = (role, message) => {
  const clone = template.content.cloneNode(true);
  const bubble = clone.querySelector(".bubble");
  bubble.classList.toggle("bubble--user", role === "user");
  clone.querySelector(".bubble__role").textContent = role === "user" ? "You" : "Gemini";
  clone.querySelector(".bubble__time").textContent = timestamp();
  clone.querySelector(".bubble__text").textContent = message;
  return clone;
};

const appendMessage = (role, message) => {
  const node = createBubble(role, message);
  chatWindow.appendChild(node);
  chatWindow.scrollTop = chatWindow.scrollHeight;
};

const resetChat = () => {
  history = [];
  chatWindow.innerHTML = `
    <div class="empty-state">
      <h2>Hey there 👋</h2>
      <p>Kick off the conversation. I'll keep the thread tidy and responsive.</p>
    </div>
  `;
};

const sendToOpenRouter = async () => {
  const payload = {
    model: DEFAULT_MODEL,
    temperature: 0.65,
    messages: history,
  };

  const response = await fetch("https://openrouter.ai/api/v1/chat/completions", {
    method: "POST",
    headers: {
      "Content-Type": "application/json",
      Authorization: `Bearer ${DEFAULT_API_KEY}`,
      "HTTP-Referer": "http://localhost",
      "X-Title": "Gemini Chatboard",
    },
    body: JSON.stringify(payload),
  });

  if (!response.ok) {
    const errorBody = await response.text();
    throw new Error(`HTTP ${response.status}: ${errorBody}`);
  }

  const data = await response.json();
  const choice = data.choices?.[0];
  const content = choice?.message?.content;

  if (!content) {
    throw new Error("Unexpected response payload");
  }

  if (typeof content === "string") {
    return content;
  }

  if (Array.isArray(content)) {
    return content
      .map((chunk) => {
        if (typeof chunk === "string") return chunk;
        if (chunk?.text) return chunk.text;
        return "";
      })
      .join("")
      .trim();
  }

  return JSON.stringify(content);
};

chatForm.addEventListener("submit", async (evt) => {
  evt.preventDefault();
  const value = textarea.value.trim();
  if (!value || isSending) return;

  if (history.length === 0) {
    chatWindow.innerHTML = "";
  }

  history.push({ role: "user", content: value });
  appendMessage("user", value);
  textarea.value = "";

  isSending = true;
  setStatus("Thinking...", true);

  try {
    const reply = await sendToOpenRouter();
    history.push({ role: "assistant", content: reply });
    appendMessage("assistant", reply);
    setStatus("Idle");
  } catch (error) {
    console.error(error);
    appendMessage("assistant", `⚠️ ${error.message}`);
    history.pop(); // remove failed user message context
    setStatus("Error", false);
    setTimeout(() => setStatus("Idle"), 2500);
  } finally {
    isSending = false;
    textarea.focus();
  }
});

textarea.addEventListener("input", () => {
  textarea.style.height = "auto";
  textarea.style.height = `${textarea.scrollHeight}px`;
});

newChatBtn.addEventListener("click", () => {
  if (isSending) return;
  resetChat();
  setStatus("Idle");
});

resetChat();
setStatus("Idle");
