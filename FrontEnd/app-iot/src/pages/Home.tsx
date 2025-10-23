import buttonHome from '../styles/Home.module.css';

export function Home() {
    return (
        <div className={buttonHome.home}>
            <div className={buttonHome.home_container}>
                <div className={buttonHome.content_buttons}>
                    <button className={buttonHome.temp_button}>Temperatura</button>
                    <button className={buttonHome.id_button}>RF ID</button>
                    <button className={buttonHome.identify_people}>Identificador de pessoas</button>
                </div>
            </div>
        </div>
    )
}

export default Home