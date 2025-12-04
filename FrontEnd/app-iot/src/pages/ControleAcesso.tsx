import React, { useEffect, useState } from "react";
import axios from "axios";
import styles from "../styles/ControleAcesso.module.css";
import {
  BarChart,
  Bar,
  XAxis,
  YAxis,
  CartesianGrid,
  Tooltip,
  ResponsiveContainer,
  Legend,
} from "recharts";

interface AccessData {
  time: string;
  peopleCount: number;
}

interface StatusResponse {
  detected_people: string[];
  people_count: number;
  has_presence: boolean;
  last_rfid: string;
}

export function ControleAcesso() {
  const [detectedPeople, setDetectedPeople] = useState<string[]>([]);
  const [peopleCount, setPeopleCount] = useState<number>(0);
  const [hasPresence, setHasPresence] = useState<boolean>(false);
  const [lastRfid, setLastRfid] = useState("");
  const [accessMessage, setAccessMessage] = useState("");
  const [chartData, setChartData] = useState<AccessData[]>([]);

  useEffect(() => {
    async function fetchEnvironment() {
      try {
        const response = await axios.get<StatusResponse>(
          "http://127.0.0.1:8000/api/status/"
        );

        const data = response.data;

        setDetectedPeople(data.detected_people || []);
        setPeopleCount(data.people_count ?? data.detected_people?.length ?? 0);
        setHasPresence(Boolean(data.has_presence));
        setLastRfid(data.last_rfid || "");

        // Atualiza gráfico (histórico da quantidade de pessoas)
        const now = new Date();
        setChartData((prev) => {
          const updated = [
            ...prev,
            {
              time: `${now
                .getHours()
                .toString()
                .padStart(2, "0")}:${now
                .getMinutes()
                .toString()
                .padStart(2, "0")}`,
              peopleCount: data.people_count ?? data.detected_people?.length ?? 0,
            },
          ];
          return updated.slice(-10); // mantém os últimos 10 registros
        });

        // Valida automaticamente o RFID, se houver
        if (data.last_rfid) {
          const rfidResp = await axios.post(
            "http://127.0.0.1:8000/rfid_validation/",
            {
              rfid: data.last_rfid,
            }
          );
          setAccessMessage(rfidResp.data.message);
        }
      } catch (error) {
        console.error("Erro ao buscar ambiente:", error);
      }
    }

    fetchEnvironment();
    const interval = setInterval(fetchEnvironment, 3000);
    return () => clearInterval(interval);
  }, []);

  return (
    <div className={styles.container}>
      <h1 className={styles.title}>🔐 Controle de Acesso</h1>

      {/* Cards principais */}
      <div className={styles.cards}>
        <div className={styles.card}>
          <span className={styles.icon}></span>
          <h3>Pessoas Detectadas</h3>
          <p>{peopleCount}</p>
        </div>

        <div className={styles.card}>
          <span className={styles.icon}></span>
          <h3>Presença</h3>
          <p>{hasPresence ? "Sim" : "Não"}</p>
        </div>

        <div className={styles.card}>
          <span className={styles.icon}></span>
          <h3>Último RFID</h3>
          <p>{lastRfid || "Nenhum"}</p>
        </div>

        <div className={styles.card}>
          <span className={styles.icon}></span>
          <h3>Nome da pessoa</h3>
          <p className={styles.message}>
            {accessMessage || "Aguardando leitura..."}
          </p>
        </div>
      </div>

      {/* Lista de pessoas */}
      <div className={styles.peopleSection}>
        <h2>Pessoas no ambiente</h2>
        {detectedPeople.length ? (
          <ul className={styles.list}>
            {detectedPeople.map((p, i) => (
              <li key={i} className={styles.person}>
                {p}
              </li>
            ))}
          </ul>
        ) : (
          <p>Nenhuma pessoa detectada</p>
        )}
      </div>

      {/* Gráfico */}
      <div className={styles.chart}>
        <h2>📊 Histórico de pessoas detectadas</h2>
        <ResponsiveContainer width="100%" height={300}>
          <BarChart data={chartData}>
            <CartesianGrid strokeDasharray="3 3" />
            <XAxis dataKey="time" />
            <YAxis />
            <Tooltip />
            <Legend />
            <Bar
              dataKey="peopleCount"
              name="Pessoas Detectadas"
              fill="#007BC0"
            />
          </BarChart>
        </ResponsiveContainer>
      </div>
    </div>
  );
}

export default ControleAcesso;
