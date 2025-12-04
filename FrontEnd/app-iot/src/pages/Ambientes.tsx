import { useEffect, useState } from "react";
import axios from "axios";
import styles from "../styles/Ambientes.module.css";

interface EnvironmentStatus {
  id: number;
  detected_people: string[];
  people_count: number;
  has_presence: boolean;
  temperature: number;
  humidity: number;
  last_rfid: string;
  light_white: boolean;
  light_blue: boolean;
  light_green: boolean;
  light_red: boolean;
  last_update: string; // ISO string
}

export function Ambientes() {
  const [environment, setEnvironment] = useState<EnvironmentStatus | null>(null);
  const [loading, setLoading] = useState(true);

  useEffect(() => {
    async function fetchEnvironment() {
      try {
        const response = await axios.get<EnvironmentStatus>(
          "http://192.168.234.48:8000/api/status/"
        );
        setEnvironment(response.data);
      } catch (error) {
        console.error("Erro ao buscar dados do ambiente:", error);
      } finally {
        setLoading(false);
      }
    }

    fetchEnvironment();
    const interval = setInterval(fetchEnvironment, 5000); // atualiza a cada 5s
    return () => clearInterval(interval);
  }, []);

  if (loading) return <p>Carregando...</p>;
  if (!environment) return <p>Nenhum dado disponível</p>;

  const formattedDate = new Date(environment.last_update).toLocaleString();

  return (
    <div className={styles.ambientes}>
      {/* Cabeçalho estilo histórico */}
      <header className={styles.header}>
        <div>
          <h1>Histórico do Ambiente 🌎</h1>
          <p className={styles.subtitle}>
            Último registro em <strong>{formattedDate}</strong>
          </p>
        </div>

        <a
          href="https://docs.google.com/spreadsheets/d/1xmz9Eh21_zbpPBQOPfO2zq2CSRKBF5INAc7_s1Oahr8/edit?usp=sharing"
          target="_blank"
          rel="noreferrer"
          className={styles.sheetButton}
        >
          Ver Google Sheet
        </a>
      </header>

      {/* Tabela de histórico do último status */}
      <section className={styles.historySection}>
        <h2>Registro atual</h2>

        <div className={styles.historyTableWrapper}>
          <table className={styles.historyTable}>
            <tbody>
              <tr>
                <th>ID do registro</th>
                <td>{environment.id}</td>
              </tr>
              <tr>
                <th>Pessoas detectadas (nomes)</th>
                <td>
                  {environment.detected_people.length > 0
                    ? environment.detected_people.join(", ")
                    : "Nenhuma pessoa detectada"}
                </td>
              </tr>
              <tr>
                <th>Quantidade de pessoas (people_count)</th>
                <td>{environment.people_count}</td>
              </tr>
              <tr>
                <th>Presença detectada</th>
                <td>{environment.has_presence ? "Sim" : "Não"}</td>
              </tr>
              <tr>
                <th>Último RFID lido</th>
                <td>{environment.last_rfid || "Nenhum cartão lido ainda"}</td>
              </tr>
              <tr>
                <th>Temperatura</th>
                <td>{environment.temperature.toFixed(1)} °C</td>
              </tr>
              <tr>
                <th>Umidade</th>
                <td>{Number(environment.humidity).toFixed(1)} %</td>
              </tr>
              <tr>
                <th>Luz branca</th>
                <td>{environment.light_white ? "Ligada" : "Desligada"}</td>
              </tr>
              <tr>
                <th>Luz azul</th>
                <td>{environment.light_blue ? "Ligada" : "Desligada"}</td>
              </tr>
              <tr>
                <th>Luz verde</th>
                <td>{environment.light_green ? "Ligada" : "Desligada"}</td>
              </tr>
              <tr>
                <th>Luz vermelha</th>
                <td>{environment.light_red ? "Ligada" : "Desligada"}</td>
              </tr>
            </tbody>
          </table>
        </div>
      </section>
    </div>
  );
}
