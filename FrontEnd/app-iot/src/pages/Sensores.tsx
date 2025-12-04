import React, { useEffect, useState } from "react";
import axios from "axios";
import styles from "../styles/Sensores.module.css";
import {
  LineChart,
  Line,
  XAxis,
  YAxis,
  CartesianGrid,
  Tooltip,
  Legend,
  ResponsiveContainer,
} from "recharts";

interface SensorData {
  time?: string;
  temperature: number;
  humidity: number;
}

export function Sensores() {
  const [data, setData] = useState<SensorData[]>([]);
  const [loading, setLoading] = useState(true);

  // estado da luz
  const [isLightOn, setIsLightOn] = useState(false);
  const [lightLoading, setLightLoading] = useState(false);
  const [lightError, setLightError] = useState<string | null>(null);

  useEffect(() => {
    async function fetchEnvironment() {
      try {
        const resp = await axios.get("http://127.0.0.1:8000/api/status/");
        // Se o backend retornar um objeto único, transformamos em array
        // Se já retornar um array de pontos, usamos direto.
        let incoming: SensorData[] = [];

        if (Array.isArray(resp.data)) {
          // Assumindo que resp.data é [{timestamp, temperature, humidity}, ...]
          incoming = resp.data.map((item: any) => ({
            time: item.timestamp ?? new Date().toLocaleTimeString(),
            temperature: Number(item.temperature ?? 0),
            humidity: Number(item.humidity ?? 0),
          }));
        } else if (typeof resp.data === "object" && resp.data !== null) {
          // Backend retorna um único objeto com temperatura atual
          const now = new Date();
          incoming = [
            {
              time:
                resp.data.timestamp ??
                `${now.getHours()}:${now
                  .getMinutes()
                  .toString()
                  .padStart(2, "0")}`,
              temperature: Number(resp.data.temperature ?? 0),
              humidity: Number(resp.data.humidity ?? 0),
            },
          ];
        }

        // Acumula histórico (mantém últimos 50 pontos para não crescer sem controle)
        setData((prev) => {
          const next = [...prev, ...incoming];
          return next.slice(-50);
        });
      } catch (error) {
        console.error("Erro ao buscar dados do ambiente:", error);
      } finally {
        setLoading(false);
      }
    }

    fetchEnvironment();
    const interval = setInterval(fetchEnvironment, 5000);
    return () => clearInterval(interval);
  }, []);

  // função pra ligar/desligar luz
  const handleToggleLight = async () => {
    try {
      setLightLoading(true);
      setLightError(null);

      const nextState = !isLightOn;
      const onOff = nextState ? "on" : "off";

      await axios.get("http://192.168.234.86/luz", {
        params: { on_off: onOff },
      });

      setIsLightOn(nextState);
    } catch (error) {
      console.error("Erro ao alterar estado da luz:", error);
      setLightError("Não foi possível alterar o estado da luz.");
    } finally {
      setLightLoading(false);
    }
  };

  if (loading)
    return <h2 className={styles.loading}>Carregando dados do sensor...</h2>;

  // pega o último ponto de forma segura
  const last = data.length > 0 ? data[data.length - 1] : null;

  return (
    <div className={styles.container}>
      <h1 className={styles.title}>📊 Dashboard de Sensores</h1>

      <div className={styles.cards}>
        <div className={styles.card}>
          <span className={styles.icon}>🌡️</span>
          <h3>Temperatura Atual</h3>
          <p>{last ? `${last.temperature.toFixed(1)} °C` : "--"}</p>
        </div>

        <div className={styles.card}>
          <span className={styles.icon}>💧</span>
          <h3>Umidade Atual</h3>
          <p>{last ? `${last.humidity.toFixed(1)} %` : "--"}</p>
        </div>

        {/* Card de controle da luz */}
        <div className={styles.card}>
          <span className={styles.icon}>💡</span>
          <h3>Controle da Luz</h3>
          <button
            className={styles.lightButton}
            onClick={handleToggleLight}
            disabled={lightLoading}
          >
            {lightLoading
              ? "Enviando..."
              : isLightOn
              ? "Desligar luz"
              : "Ligar luz"}
          </button>
          {lightError && <p className={styles.error}>{lightError}</p>}
        </div>
      </div>

      <div className={styles.chart}>
        <ResponsiveContainer width="100%" height={400}>
          <LineChart data={data}>
            <CartesianGrid strokeDasharray="3 3" />
            <XAxis dataKey="time" />
            <YAxis />
            <Tooltip />
            <Legend />
            <Line
              type="monotone"
              dataKey="temperature"
              name="Temperatura (°C)"
              stroke="#FF7300"
              dot={{ r: 4 }}
            />
            <Line
              type="monotone"
              dataKey="humidity"
              name="Umidade (%)"
              stroke="#007BC0"
              dot={{ r: 4 }}
            />
          </LineChart>
        </ResponsiveContainer>
      </div>
    </div>
  );
}

export default Sensores;
