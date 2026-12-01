import { useState } from 'react';

function App() {
  const [reply, setReply] = useState<string>('Нажмите кнопку для проверки');

  const checkBackend = async () => {
    try {
      const response = await fetch('http://localhost:8080/api/health');
      const data = await response.json();
      setReply(`Статус: ${data.status} — ${data.message}`);
    } catch {
      setReply('Ошибка: не удалось достучаться до C++ бэкенда');
    }
  };

  return (
    <div style={{ padding: '40px', fontFamily: 'sans-serif' }}>
      <h1>Notes App (Этап 0)</h1>
      <button onClick={checkBackend} style={{ padding: '10px 20px', fontSize: '16px' }}>
        Проверить связь с C++
      </button>
      <p style={{ marginTop: '20px', fontSize: '18px' }}>{reply}</p>
    </div>
  );
}

export default App;